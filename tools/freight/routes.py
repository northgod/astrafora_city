"""Read-only survey of the v002 terrain. Run --write only to rebake the local route chart."""
import argparse
from pathlib import Path
import math, struct, json

import numpy as np
import shapely as sh
import networkx as nx
from scipy.spatial import cKDTree

HERE = Path(__file__).resolve().parent
CITY = HERE.parents[1]
SETTINGS = CITY.parents[1] / '01_Novel/settings/舞台設定'
def read(name):
    return json.loads((SETTINGS / name).read_text(encoding='utf-8-sig'))

def chart():
    town = read('アストラフォラ都市設計_v002/地形と水系.json')
    quay = read('アストラフォラ街道と河港_v001/街道と河岸.json')['reach']['nw']['inland']
    with (CITY / 'resources/island_v002.bin').open('rb') as f:
        assert f.read(8) == b'ELNE0002'
        def layer(integer=False):
            n, m = struct.unpack('<II', f.read(8))
            return np.frombuffer(f.read(4*n*m), '<i4' if integer else '<f4').reshape(n, m).astype(int if integer else float)
        v, t, edges, wall, gates, spans, plots, trees, docks = [layer(i == 1) for i in range(9)]
    roads = town['roads']
    line = sh.LineString
    # Use intersections of actual street axes. Do not cut through the clock,
    # the dormitory stairs, an intake weir or a block of houses.
    radials = [line(roads['spines'][k]) for k in ('north','east','south','west')]
    streets = [line(a) for a in roads['additional']]
    ring = sh.Point(85,65).buffer(286,quad_segs=100).exterior
    dest = [[-476,1175],[631,886],[-1410,-214],[-115,-435],[129,-729],[0,-887],[128,-1430],[974,122]]
    inner = [*radials,*streets,ring,line([(0,-560),(0,-502),(-115,-435)]),
             line([(0,-750),(129,-729)])]
    # District streets may extend over unbuilt ground at the last mile.
    # Keep only the paved parts, plus surveyed decks, on freight routes.
    decks = [line(np.reshape(d[:4],(2,2))).buffer(d[4]/2) for d in spans]
    decks.append(line([(0,-925),(0,-965)]).buffer(8))
    paved = sh.coverage_union_all(sh.polygons(v[t[t[:,3]==2,:3],:2]))
    carriage = sh.union_all([paved.buffer(.01),*decks])
    passable = carriage.buffer(-1.52)
    blocked = sh.Point(0,0).buffer(122)
    inner.append(line([(0,-887),(0,-750)]))
    inner.append(line([town['points'][s][1:3] for s in ('market','approach1','approach2')]))
    net = nx.Graph()
    def node(p):
        return tuple(np.round(p,5))
    for part in sh.get_parts(sh.union_all(inner)):
        a = list(part.coords)
        for x,y in zip(a,a[1:]):
            center = line([x,y])
            if not center.intersects(blocked) and passable.covers(center):
                net.add_edge(node(x),node(y),weight=center.length)
    # A trunk goes through the north gate once. Two paved branches of the
    # wholesale court join the surveyed road, widened in the renderer.
    shore = docks[0,:2] - docks[0,2:4]*9
    z = docks[0,2:4]; x = np.array([z[1],-z[0]])
    def local(u,d):
        return shore - x*(103+u) + z*d
    handoffs = [local(u,117) for u in (53,185)]
    old = line(quay)
    branches = []
    for p in handoffs:
        # z coordinate of the road centre on the unloading lane
        q = line([p,p+z*75]).intersection(old)
        j = 0 if q.x < quay[1][0] else 1
        branches.append([p,q.coords[0],*quay[j+1:]])
    for route in branches:
        assert passable.covers(line(route[1:])), 'old road'
    # The two quays keep their surveyed approaches. Before the old right
    # angle, bring carts round to the north-south axis in a single sweep.
    origin = np.array(quay[-1], dtype=float)
    axis = np.array(roads['spines']['north'][1])-origin
    axis /= np.linalg.norm(axis)
    east = np.array([-axis[1],axis[0]])
    radius = 24
    center = origin - east*radius - axis*14
    approach = np.array(quay[-2])-center
    angle = math.atan2(approach@axis,approach@east)-math.tau
    tangent = angle + math.acos(radius/np.linalg.norm(approach))
    curve = [(center + radius*(east*math.cos(t)+axis*math.sin(t))).tolist()
             for t in np.linspace(tangent,0,19)]
    trunk = [*quay[:-1],*curve,quay[-1]]
    paved_new = line(trunk).buffer(9.5, cap_style='flat')
    assert not paved_new.intersects(sh.union_all([line(s.reshape(2,2)) for s in wall])), 'wall'
    xyz = v[t[:,:3]]
    around = (xyz[:,:,1].max(1)>1200) & (xyz[:,:,1].min(1)<1410) & (xyz[:,:,0].min(1)<-440) & (xyz[:,:,0].max(1)>-1320)
    roadbed = sh.union_all(sh.polygons(xyz[around & (t[:,3]<256),:,:2]))
    assert roadbed.buffer(.01).covers(paved_new), 'dry approach'
    drive = sh.union_all([carriage,paved_new]).buffer(-1.52)
    branches = [[*b[:2],*trunk[1:]] for b in branches]
    for route in branches:
        assert drive.covers(line(route[1:])), 'new road'
    head = tuple(quay[-1])
    path = []
    for a in dest:
        if not nx.has_path(net, head, tuple(a)):
            raise ValueError(('missing crossing',a))
        path.append(line(nx.shortest_path(net,head,tuple(a),weight='weight')).simplify(.45))
    def pts(l):
        return np.round(sh.get_coordinates(l),2).tolist()
    # Heights from the renderer's triangle planes and bridge surfaces.
    # Count ascent and descent separately as the cart returns empty.
    tri = xyz[(t[:,3]==2) | (around & (t[:,3]<256))]
    tree = cKDTree(tri[:,:,:2].mean(axis=1))
    def climb(route):
        xy = sh.get_coordinates(sh.segmentize(route,6))
        q = tri[tree.query(xy,k=64)[1]]
        a,b,c = q[:,:,0],q[:,:,1],q[:,:,2]
        def cross(u,w):
            return u[:,:,0]*w[:,:,1]-u[:,:,1]*w[:,:,0]
        p = xy[:,None,:]-a[:,:,:2]
        den = cross(b-a,c-a)
        i = cross(p,c-a)/den
        j = cross(b-a,p)/den
        inside = np.minimum(np.minimum(i,j),1-i-j)
        k = np.arange(len(xy)),inside.argmax(axis=1)
        heights = (a[:,:,2]+i*(b-a)[:,:,2]+j*(c-a)[:,:,2])[k]
        covered = inside[k]>=-.001
        for deck,level in zip(decks,[*spans[:,5],5]):
            ids = sh.contains_xy(deck,*xy.T)
            heights[ids] = level
            covered |= ids
        assert covered.all(),xy[~covered][:3]
        steps = np.diff(heights)
        return [round(route.length),float(round(sum(np.maximum(0,steps)),1)),float(round(sum(np.maximum(0,-steps)),1))]
    measures = []
    for l in path:
        assert passable.covers(l)
        pair = [climb(line([*a[1:],*l.coords[1:]])) for a in branches]
        for branch,m in zip(branches,pair):
            m[0] += round(math.dist(*branch[:2]))
        measures.append(pair)
    # Keep the plan self-contained for offline use.
    water = sh.coverage_union_all(sh.polygons(v[t[t[:,3]>=256,:3],:2]))
    water = water.intersection(sh.box(-2350,-2120,2290,2040)).simplify(5)
    bank = [pts(line(r.coords)) for p in sh.get_parts(water) if p.geom_type=='Polygon' for r in [p.exterior,*p.interiors]]
    outline = [pts(a.simplify(3)) for a in sh.get_parts(sh.line_merge(sh.MultiLineString(wall.reshape(-1,2,2).tolist())))]
    # The map uses the same house fronts as the local building register.
    places = json.loads((CITY/'ecology'/'建築周辺.json').read_text(encoding='utf-8-sig'))['places']
    factors = []
    for name in ('Apple','Grain','Honey','Flour','Dye','Citrus','Wood','Bolts','Paper','Rope','Herb'):
        p = np.array(places['gate'+name]['anchor'])
        outward = east*np.sign((p-origin)@east)
        factors.append(pts(line([p,p+outward*14])))
    return dict(trunk=pts(line(trunk)),bank=bank,wall=outline,factors=factors,
                axes=[pts(l.simplify(2)) for l in inner+list(map(line,roads['outerBridges'].values()))],
                branches=[pts(line(b)) for b in branches],paths=list(map(pts,path)),measures=measures)

if __name__ == '__main__':
    arg = argparse.ArgumentParser()
    arg.add_argument('--write',action='store_true')
    data = chart()
    print('8 destinations × 2 exits, 3.04 m clear on plan',data['measures'])
    out = HERE/'routes.js'
    js = '// Generated by routes.py from island_v002.bin and the surveyed roads.\n' + 'globalThis.riverRoutes=' + json.dumps(data,separators=(',',':')) + ';\n'
    header = CITY/'source'/'north_road.hpp'
    code = '// Generated by tools/freight/routes.py. East, north in metres.\nconstexpr float highway[][2]={\n'
    code += ''.join('    {%.2ff,%.2ff},\n' % tuple(p) for p in data['trunk']) + '};\n'
    if arg.parse_args().write:
        out.write_text(js,encoding='utf8')
        header.write_text(code,encoding='utf8')
    else:
        assert out.read_text(encoding='utf8') == js
        assert header.read_text(encoding='utf8') == code
