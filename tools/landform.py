"""Bake the story's v002 island into the renderer's metre frame (no textures).
Run from this checkout with the atlas tools, NumPy, SciPy and Shapely >= 2.1.
The viewer only needs the baked resource. Every layer uses east/north relative
to the clock. Historical envelopes describe occupation, never building age.
"""
from pathlib import Path
import json
import math
import struct
import sys

project = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(project.parents[3] / 'tools' / 'astrafora-atlas'))
from terrain3d import City, Districts, Relief, split, np, sh, Line, Point, Poly, union_all, cKDTree, smooth
from districts import rect
from history_map import geo_polys, curve, coord

settings = project.parents[1] / '01_Novel/settings/舞台設定'


def segments(g, step):
    for line in sh.get_parts(g):
        if line.geom_type not in ('LineString','LinearRing'):
            continue
        pts = sh.get_coordinates(sh.segmentize(line, step))
        for a,b in zip(pts,pts[1:]):
            if math.dist(a,b) > .04:
                yield [*a,*b]


def tiled(poly, grid):
    # Boolean overlays scale poorly with every field edge in the scene.
    # Clip once per block along existing tile edges, then triangulate locally.
    sh.prepare(poly)
    result = []
    for i in range(0,grid.shape[0],32):
        for j in range(0,grid.shape[1],32):
            sub = grid[i:i+32,j:j+32].reshape(-1)
            box = sh.box(*sub[0].bounds[:2],*sub[-1].bounds[2:])
            if not poly.intersects(box):continue
            region = sh.get_parts(poly.intersection(box))
            region = union_all(region[sh.get_type_id(region)==3])
            if region.area < 1e-6:continue
            sh.prepare(region)
            result.append(split(region,sub))
    return np.vstack(result)


def bake(dest):
    p = City(settings / 'アストラフォラ都市設計_v002')
    roads = json.loads((settings / 'アストラフォラ街道と河港_v001/街道と河岸.json').read_text(encoding='utf-8-sig'))
    now = json.loads((project / 'resources/coordinates.json').read_text(encoding='utf-8-sig'))
    for key, pt in now['points'].items():
        assert pt[1:] == p.doc['points'][key][1:], key
    relief = Relief(p)
    town = Districts(p)
    rng = np.random.default_rng(65214)
    outer = [Line(roads['roads'][k]['route']) for k in ('north','east','south','west')]
    buried = Line(curve([coord(p.nodes['W']),*p.doc['palaeo']['formerDrain']])[0])
    assert buried.distance(Point(p.points['lane'])) < .001
    # The four causeways and the actual spans crossing wet ground are distinct.
    gates = []
    for name,line in p.bridges.items():
        a,b = line.coords
        gates.append([*a,*b,p.doc['points'][name][3]])
    decks, elbow = [], []
    for mid,line,angle in town.decks:
        if math.dist(mid,(-244.5,-912.82)) < 2 or math.dist(mid,(0,-945)) < 2:
            continue  # the two bespoke crossings have their own decks and quays
        v = np.array([math.cos(angle),math.sin(angle)])
        width = 19 if line.length > 80 else 16 if abs(mid[1]) < 220 else 10
        y = 5 if mid[1] < -1690 else 6.5 if mid[1] > 1500 else 5.5 if width==19 else 4.5
        a,b = line.coords[0]-v*2,line.coords[-1]+v*2
        if not p.wet.covers(Point((a+b)*.5)):
            # The road turns on the water at the east wharf. Its chord
            # misses the channel entirely. Keep both legs on a shared pier.
            assert len(line.coords)==3 and not elbow
            pivot = line.coords[1]
            assert p.wet.covers(Point(pivot))
            elbow = [[*a,*pivot,width,y],[*pivot,*b,width,y]]
        else:
            decks.append([*a,*b,width,y])
    assert len(decks)==16 and len(elbow)==2 and len(gates)==4
    decks.extend(elbow)
    # Piers at the head of the timber raft trade and downstream freight quay.
    piers,access = [], []
    for record in roads['reach'].values():
        q = p.links[record['link']]
        s = q.len * record['fraction']
        a = np.array(q.line.interpolate(s).coords[0])
        v = np.array(q.line.interpolate(s+1).coords[0])-a
        t = np.array([v[1],-v[0]])/np.linalg.norm(v)
        ray = Line([a,a+t*300])
        shore = sh.get_coordinates(ray.intersection(p.rivers.boundary))
        b = shore[np.argmin(np.linalg.norm(shore-a,axis=1))]
        piers.append([*b,*t,q.level(s)])
        if record['inland']:
            access.append(Line([b+t*4,*record['inland']]))
        else:
            access.append(Line([b+t*4, (1730,-759),(1510,-650),(1430,-528)]))
    # Local refinement without hanging edges across streets, rivers or stairs.
    def axis(pts,steps):
        return np.r_[np.concatenate([np.arange(a,b,s) for a,b,s in zip(pts,pts[1:],steps)]),pts[-1]]
    x = axis([-5200,-3000,-1640,-730,-550,-125,115,535,1700,3000,5200],[110,48,22,6,4,4,6,22,48,110])
    y = axis([-4700,-2300,-1870,-1190,-1030,-810,-130,170,1560,2270,4700],[110,48,22,4,3,6,4,22,48,110])
    bounds = sh.box(x[0],y[0],x[-1],y[-1])
    grid = sh.box(x[:-1],y[:-1,None],x[1:],y[1:,None])
    # Continue the two clipped reaches into the distant foothills.
    tails = [Line([(-3690,2280),(-4030,2550),(-4430,2600),(-4750,2960),(-5400,3220)]).buffer(102),
             Line([(3730,-2510),(4210,-2750),(4700,-3020),(5400,-3010)]).buffer(116)]
    water = union_all([p.wet,*tails]).intersection(bounds)
    school = list(p.roads['annex'].coords)[:-1]+[(-1870,-1794),(-1922,-1876),(-1996,-1898),(-2090,-1885)]
    axes = [Line(school) if line is p.roads['annex'] else line for line in town.axes]
    dry = bounds.difference(water)
    paths = [l.buffer(8 if i<9 else (6 if i<11 else 4),quad_segs=2)
             for i,l in enumerate(axes)]
    paths += [l.buffer(6,quad_segs=2) for l in outer+access]
    # Keep the approach roads continuous up to the original campus/tower precinct.
    paths += [Point(*p.points[k]).buffer(r) for k,r in
              [('civic',62),('clock',88),('market',44),('fair',45),('annex',106)]]
    streets = union_all(paths).intersection(dry)
    inside = p.land.intersection(dry).difference(streets)
    upland = dry.difference(p.land).difference(streets)
    # Follow the eight belts of strip fields on the story map.
    groups = [(-2580,-465,1080,.41),(-2699,905,775,-.36),(-863,-2110,1399,.1),
              (2490,834,806,-.46),(2269,0,608,.32),(1610,1890,745,-.41),
              (-1017,2050,1018,.18),(785,-2050,680,-.31)]
    fields = [[] for _ in range(5)]
    harvest = np.random.default_rng(534)
    allowed = upland.difference(water.buffer(35)).difference(Point(p.points['annex']).buffer(188))
    for cx,cy,span,angle in groups:
        ax = np.array([math.cos(angle),math.sin(angle)])
        for j in range(-2,3):
            i = -span*.5
            while i<span*.46:
                w = harvest.uniform(46,141)
                c = [cx,cy]+ax*(i+w/2)+np.array([-ax[1],ax[0]])*j*191
                q = Poly(rect(c,w-5,183,angle))
                i += w
                if not q.intersects(allowed):continue
                fields[harvest.integers(5)].append(q)
    farmland = []
    for group in fields:
        q = union_all(group).intersection(allowed)
        farmland.append(q)
        allowed = allowed.difference(q)
    upland = upland.difference(union_all(farmland))
    gardens = cKDTree([v.mean(axis=0) for v,_,_ in town.lots])
    beds = []
    for line,w in zip(p.oldbeds,(53,159,54)):
        beds.append((cKDTree(sh.get_coordinates(sh.segmentize(line,8))),w))
    # Follow local grades and surface directions, including both river branches.
    pts,levels,tangents = [],[],[]
    for k,q in p.links.items():
        s = np.linspace(0,q.len,1+math.ceil(q.len/3))
        xy = sh.get_coordinates(sh.line_interpolate_point(q.line,s))
        pts.extend(xy)
        levels.extend(q.level(s))
        v = np.gradient(xy,axis=0)
        tangents.extend(v/np.linalg.norm(v,axis=1)[:,None])
    river = cKDTree(pts)
    def level(xy):
        return np.take(levels,river.query(xy)[1])
    # Flatten bridge landings, with 25 m of falloff towards natural ground.
    def sample(xy):
        h = relief.sample(xy)
        e,n = xy.T
        r = np.maximum(abs(e)-3080,abs(n)-2250)
        h += smooth(0,1420,r)*(36+16*np.cos(e*.005)+13*np.sin(n*.006))
        for ax,ay,bx,by,w,z in decks+[[0,-1680,0,-1860,21,5]]:
            ij = (np.abs(xy[:,0]-(ax+bx)/2)<abs(bx-ax)/2+45)&(np.abs(xy[:,1]-(ay+by)/2)<abs(by-ay)/2+45)
            v = np.array([bx-ax,by-ay])
            d = xy[ij]-[ax,ay]
            dist = np.linalg.norm(d-np.clip(d@v/(v@v),0,1)[:,None]*v,axis=1)
            h[ij] += (z-h[ij])*(1-smooth(.55*w,.55*w+25,dist))
        for ax,ay,_,_,z in gates:
            h += (z-h)*(1-smooth(21,55,np.hypot(xy[:,0]-ax,xy[:,1]-ay)))
        return h
    verts,faces,banks = [],[],[]
    offset = 0
    for mode,poly in enumerate([upland,inside,streets,water,*farmland]):
        sh.prepare(poly)
        raw = tiled(poly,grid)
        # Store the common terrain vertices once per material; use the same
        # rounded xy on both sides of a seam, even on the long country roads.
        xy,indices = np.unique(raw.reshape(-1,2).astype('f'),axis=0,return_inverse=True)
        ix = indices.reshape(-1,3)
        h = level(xy) if mode==3 else sample(xy)
        verts.append(np.column_stack((xy,h)))
        tag = np.full(len(ix),mode)
        if mode==1:
            tag[gardens.query(raw.mean(axis=1))[0] < 20] = 9
        if mode in (0,1):
            centers = raw.mean(axis=1)
            for kd,w in beds:
                dist = kd.query(centers)[0]
                fringe = dist < w*1.32
                tag[fringe] = 10+np.rint(9*smooth(.14,1.32,dist[fringe]/w)).astype(int)
        if mode==3:
            tangent = np.take(tangents,river.query(raw.mean(axis=1))[1],axis=0)
            tag = 256+np.rint((np.arctan2(tangent[:,1],tangent[:,0])%math.tau)*256/math.tau).astype(int)%256
            # Exact exposed water edges, including islands, ponds and old cuts.
            lines = np.sort(np.concatenate([ix[:,[0,1]],ix[:,[1,2]],ix[:,[2,0]]]),axis=1)
            edges,counts = np.unique(lines,axis=0,return_counts=True)
            edges = edges[counts==1]
            co = xy[edges].mean(axis=1)
            edges = edges[(abs(co[:,0])<5199.99)&(abs(co[:,1])<4699.99)]
            banks = np.column_stack([edges+offset,sample(xy)[edges]])
        faces.append(np.column_stack((ix+offset,tag)))
        offset += len(xy)
    # Wall gaps use the water polygons, not a fixed radius around the tower.
    freight = p.wall.intersection(access[1])
    assert freight.geom_type=='Point'
    u = access[1].project(freight)
    out = access[1].interpolate(u-4)
    postern = [[freight.x,freight.y,out.x,out.y]]
    breaks = union_all([p.wet.buffer(4),freight.buffer(9),*[Point(row[:2]).buffer(13) for row in gates]])
    walls = list(segments(p.wall.difference(breaks),15))
    # Envelopes are deliberately soft evidence. The earliest surviving street
    # determines scale and palette, leaving later repairs to the material layer.
    sites = [(v,h,k) for v,h,k in town.lots if k>=2]
    polygons = sh.polygons([row[0] for row in sites])
    centers = sh.centroid(polygons)
    period = np.zeros(len(sites),int)
    for i,region in enumerate(geo_polys(p),1):
        period[(period==0)&sh.contains(region,centers)] = i
    period[(period<=2)&sh.intersects(polygons,buried.buffer(14))] = 3
    assert period.min()==1 and period.max()==6
    lots = []
    for (v,h,k),stage,poly in zip(sites,period,polygons):
        if any(line.distance(poly)<8 for line in access):continue
        a,b = v[1]-v[0],v[2]-v[1]
        w,d = np.linalg.norm(a),np.linalg.norm(b)
        lots.append([*v.mean(axis=0),*(b/d),w,d,h,k,stage])
    # Non-radial groves: keep the old channels and the SE floodplain open.
    occupied = union_all([streets.buffer(5),p.wet.buffer(8),p.wall.buffer(9),
                          union_all([v for _,v in p.houses]).buffer(8),
                          union_all(polygons).buffer(4),Point(p.points['annex']).buffer(171),
                          *[Poly(v).buffer(20) for v in town.special.values()]])
    sh.prepare(occupied)
    trees = []
    for cx,cy,r in p.doc['terrain']['woods']+[
        [-2210,-1760,518],[-2650,540,460],[-2240,894,244],[-870,1970,215],
        [1973,1814,364],[1512,-1035,177],[907,-1830,158]]:
        n = int(23+r*.58)
        xy = [cx,cy]+rng.normal(size=(n,2))*r*.48
        for a,b in xy[~sh.contains_xy(occupied,*xy.T)]:
            if -2320<b<2200:trees.append([a,b,rng.uniform(7,19)])
    # Scattered trees break up the shore; shade never blocks the approaches.
    for line in [*p.oldbeds,*[q.line for q in p.links.values() if q.river]]:
        samples = sh.get_coordinates(sh.segmentize(line,13))
        xy = samples[rng.integers(0,len(samples),len(samples)*4)]+rng.normal(size=(len(samples)*4,2))*86
        for a,b in xy[~sh.contains_xy(occupied,*xy.T)]:
            if -2180<b<2190 and abs(a)<2880:
                trees.append([a,b,rng.uniform(8,20)])
    # Boat tracks and approach streets are open polylines in the current era.
    tracks = []
    for keys in [('inlet','westcut','walk1','walk2','walk3','yard','pool','eastOut'),
                 ('west','south','wash')]:
        route = Line([pt for key in keys for pt in p.links[key].line.coords])
        tracks.append(sh.get_coordinates(sh.segmentize(route,7)))
    streets_in = [list(p.roads[k].coords)[:-1] for k in ('east','north','west')]
    streets_in[0].extend([(330,42),(184,30),(115,9)])
    streets_in[1].extend([(-103,304),(-53,169),(-45,85)])
    streets_in[2].extend([(-178,57),(-92,47)])
    # Map the depression as a worn joint only on the visible stretch of paving.
    trace = list(segments(buried.intersection(Point(p.points['lane']).buffer(24)),1.35))
    layers = [np.vstack(verts),np.vstack(faces),banks,walls,gates,decks,lots,trees,piers,trace,
              *streets_in,*tracks,school,postern]
    # No folded faces, gaps or overlaps in plan after quantizing for the GPU.
    triangles = layers[0].astype('<f4')[layers[1][:,:3],:2].astype(float)
    signed = np.linalg.det(triangles[:,1:]-triangles[:,:1])*.5
    assert signed.min()>0 and abs(signed.sum()-bounds.area)<.1
    assert all(p.wet.covers(Point(np.mean(np.reshape(d[:4],(2,2)),axis=0))) for d in decks)
    sh.prepare(p.wet)
    assert not sh.intersects(p.wet,polygons).any()
    with dest.open('xb') as f:
        f.write(b'ELNE0002')
        for i,rows in enumerate(layers):
            a = np.asarray(rows,dtype='<u4' if i==1 else '<f4')
            assert a.ndim==2 and len(a) and np.isfinite(a).all()
            f.write(struct.pack('<II',*a.shape))
            f.write(a.tobytes())
    print('Vertices, triangles, banks, walls, gates, decks, parcels, trees, wharves, joints, paths, postern')
    print([len(rows) for rows in layers], np.bincount(period)[1:],dest.stat().st_size)


if __name__=='__main__':
    bake(Path(sys.argv[1]))
