"""Parcel-based land use for the island renderer. Read --landscan output, check by default."""
from collections import defaultdict, Counter
from pathlib import Path
import argparse
import json
import math
import sys
import numpy as np
import shapely as sh
from scipy.spatial import cKDTree

HERE=Path(__file__).resolve().parent
CITY=HERE.parents[1]
sys.path.insert(0,str(CITY/'ecology'))
from buildings import layers

def read_js(path):
    return json.loads((CITY/path).read_text(encoding='utf8').split('=',1)[1].strip().rstrip(';'))

def census(path,p):
    lots=defaultdict(list)
    for line in path.read_text(encoding='utf8',errors='replace').splitlines():
        if not line.startswith('PARCEL '):continue
        _,num,j,count,code,x,y,h,*dh=line.split()
        i=int(num)-1
        assert 0<=i<len(p) and abs(float(x)-p[i,0])<.002 and abs(float(y)-p[i,1])<.002
        assert int(j)==len(lots[i]) and int(code) in range(4) and len(dh)==4
        lots[i].append((int(code),int(count),float(h),*map(float,dh)))
    assert len(lots)>len(p)*.9
    assert all(all(r[:2]==(a[0][0],len(a)) for r in a) for a in lots.values())
    return lots

def blocks(xy,wards,chart,ids):
    # Adjacency inside a land mass. Never jump a road or a channel to fill a quota.
    edges=cKDTree(xy).query_pairs(54,output_type='ndarray')
    borders=[*map(sh.LineString,chart['roads']),*(sh.LineString(poly+[poly[0]]) for poly in chart['land'])]
    paths=sh.linestrings(xy[edges])
    hit=sh.STRtree(borders).query(paths,predicate='intersects')[0]
    eligible=np.ones(len(edges),bool)
    eligible[hit]=False
    near=defaultdict(set)
    for a,b in edges[eligible]:
        if a in ids and b in ids and wards[a]==wards[b]:
            near[a].add(int(b))
            near[b].add(int(a))
    groups=[]
    left=set(ids)
    for root in sorted(ids,key=lambda i:(wards[i],-round(xy[i,1]/36),xy[i,0],i)):
        if root not in left:continue
        q=[root]
        left.remove(root)
        for j in q:
            for k in sorted(near[j]&left):
                if math.dist(xy[k],xy[root])<=172:
                    q.append(k)
                    left.remove(k)
        groups.append(set(q))
    # Fold small tails into a directly adjacent block, keeping the diameter bounded.
    which={i:b for b,g in enumerate(groups) for i in g}
    for b,g in enumerate(groups):
        if len(g)>=10:continue
        adj=Counter(which[j] for i in sorted(g) for j in sorted(near[i]-g))
        for dest,_ in adj.most_common():
            joined=groups[dest]|g
            if np.linalg.norm(np.ptp(xy[sorted(joined)],axis=0))>352:continue
            for i in g:which[i]=dest
            groups[dest]=joined
            g.clear()
            break
    result=[sorted(g) for g in groups if g]
    assert sorted(i for g in result for i in g)==sorted(ids)
    for group in result:
        todo=[group[0]]
        seen=set(todo)
        for i in todo:
            unseen=near[i].intersection(group)-seen
            seen.update(unseen)
            todo.extend(unseen)
        assert seen==set(group)
    return result,near

def distance(xy,paths):
    _,dist=sh.STRtree([sh.LineString(a) for a in paths]).query_nearest(
        sh.points(xy),all_matches=False,return_distance=True)
    return dist

def entrances(p,lots,prior,road):
    # Sweep the opening, not just the centre of a plot. The view cone
    # additionally includes the offset photographer and the opposite wall.
    xy=p[:,:2]
    f=p[:,2:4]
    x=np.column_stack((-f[:,1],f[:,0]))
    w,d=p[:,4:5],p[:,5:6]
    hulls=sh.polygons(np.stack([xy+x*w*j*.5+f*d*k*.5 for j,k in [(-1,-1),(1,-1),(1,1),(-1,1)]],1))
    index=sh.STRtree(hulls)
    pair=np.array([i in lots and len(lots[i])==2 for i in range(len(p))])[:,None]
    options=[]
    for sign in [1,-1]:
        base=xy+sign*f*d*.5
        cost=np.zeros(len(p))
        for shift in (-1,1):
            door=base+x*w*pair*shift*.25
            for depth,penalty in [(1.98,4000),(2.2,500),(4.3,20),(6,2)]:
                span=sh.linestrings(np.stack([door+sign*f*.14,door+sign*f*depth],1))
                a,b=index.query(span,predicate='dwithin',distance=.58 if depth<2 else .8)
                cost[np.unique(a[a!=b])]+=penalty
        heights=np.array([max(abs(h[3 if sign==1 else 4]) for h in lots[i]) if prior[i]==0 else 0 for i in range(len(p))])
        cost+=heights*8+np.minimum(120,distance(base,road))*.034
        free=np.zeros(len(p))
        for reach in (2,3,4,5,6,7,8):
            # Reserve the full lateral width of the selected camera frustum.
            q=base+sign*f*reach
            rect=sh.polygons(np.stack([v+x*w*.46*side for v,side in [(base,1),(base,-1),(q,-1),(q,1)]],1))
            a,b=index.query(rect,predicate='intersects')
            ok=np.ones(len(p),bool)
            ok[a[a!=b]]=False
            free[ok]=reach
        options.append((cost-free*.27,free))
    choose=options[0][0]<=options[1][0]
    # The parcel diagram does not contain the west bank structures. In the
    # 3D clearance audit P0537's east entrance intersects the existing scene.
    choose[537-1]=False
    return np.where(choose,1,-1),np.where(choose,options[0][1],options[1][1])

def place(scan):
    land=layers(CITY/'resources/island_v002.bin')
    p=np.array(land['plots'])
    total=len(p)
    lots=census(scan,p)
    model=read_js('tools/welfare/survey.js')
    base=next(x for x in model['cases'] if x['pop']==203000)
    chart=model['chart']
    xy=p[:,:2]
    assert np.max(abs(xy-np.array(chart['plots'][3:])))<=.501
    wards=np.array(chart['wards'][3:])
    w,d,h,k,era=p[:,4:].T
    footprint=w*d
    prior=np.array([lots[i][0][0] if i in lots else -1 for i in range(total)])
    assert set(np.where(prior==2)[0])=={a['plot'] for r in base['sites'] for a in r if a['plot']>=0}
    # Fixed frontage IDs with explicit names in the art team's original registry.
    records=json.loads((CITY/'ecology/建築周辺.json').read_text(encoding='utf8'))['places']
    fixed={int(i[1:])-1:s['name'] for i,s in records.items() if s['anchor']=='plot' and i.startswith('P')}
    assert all(prior[i]!=0 for i in fixed)
    groups,adj=blocks(xy,wards,chart,lots)
    faces,reach=entrances(p,lots,prior,chart["roads"])
    points=json.loads((CITY/'resources/coordinates.json').read_text(encoding='utf8'))['points']
    def nearest(keys):
        return cKDTree([points[k][1:3] for k in keys.split()]).query(xy)[0]
    bank=distance(xy,[[(a,b),(u,v)] for a,b,u,v,*_ in land['banks']])
    road=distance(xy,chart['roads'])
    freight=distance(xy,read_js('tools/freight/routes.js')['paths'])
    dock=nearest('north market station artisan east')
    civic=nearest('clock civic council sanctuary quad library')
    # Capacity and demand are design variables for this fictional city.
    # All masks run before scoring. No invented population is used to fill empty lots.
    trade=.06+.13*(k==3)+.09*(era==5)+.26*np.exp(-freight/82)+.21*np.exp(-road/54)+.16*np.exp(-dock/205)+.1*np.exp(-bank/57)
    service=.039+.16*np.exp(-civic/220)+.052*np.exp(-road/88)+.032*(k==2)
    weight=footprint*np.clip(np.floor(h/3.3),2,5)*np.choose(k.astype(int)-2,[.46,.73,1.])*np.where(era==5,.72,1.)
    # The welfare forecast counts 500 residents per dormitory separately.
    # Use largest remainders, so the district and block tables add up exactly.
    def distribute(n,weights):
        values=n*np.asarray(weights,dtype=float)/sum(weights)
        result=np.floor(values).astype(int)
        for j in np.argsort(result-values,kind='stable')[:n-sum(result)]:result[j]+=1
        assert sum(result)==n and np.all(result>=0)
        return result.tolist()
    students=np.bincount(chart['wards'][:3],minlength=5)*500
    people=distribute(base['pop']-int(sum(students)),np.bincount(wards,weights=weight))
    assert all(abs(people[r]+students[r]-row[0])<=1 for r,row in enumerate(base['wards']))
    counts=[0]*5
    rows=[None]*total
    profiles=['家を掃く人','布を繕う家','苗を育てる家','本を読む家','小さな子のいる家','荷を運ぶ家']
    useNames=['住宅','商い・工房','公共・共用']
    shapes=['既設・別計画','切妻の家','並び家','共同住宅','高台の邸宅']
    neighbors=[]
    for b,group in enumerate(groups):
        for i in group:
            if prior[i]==0:
                neighbors.extend((i,j) for j in sorted(adj[i]) if i<j and j in group and prior[j]==0)
    def allocate(scale):
        use=np.full(total,-1)
        use[prior==1]=0
        use[prior==2]=2
        use[prior==3]=1
        for g in groups:
            # Work in parcel counts, not hectares or individual split gables.
            available={i for i in g if prior[i]==0}
            for kind,prob,utility in [(2,service,service+.11*np.minimum(footprint/340,1)),
                                      (1,np.minimum(.62,trade*scale),trade)]:
                seats=max(0,round(sum(prob[g]))-sum(use[g]==kind))
                for _ in range(min(len(available),seats)):
                    def rank(i):
                        local=sum(use[j]==kind for j in adj[i])
                        return (utility[i]+(.018 if kind==1 else -.061)*min(local,3),-i)
                    pick=max(available,key=rank)
                    use[pick]=kind
                    available.remove(pick)
            for i in available:use[i]=0
        return use
    alternatives=[allocate(z) for z in (.72,1.,1.28)]
    use=alternatives[1]
    pairs={}
    for i,j in sorted(neighbors,key=lambda ab:(math.dist(*xy[list(ab)]),ab)):
        if use[i] or use[j] or i in pairs or j in pairs or math.dist(xy[i],xy[j])>36:continue
        if ((i*31+j*17)%5)>1:continue
        pairs[i]=j
        pairs[j]=i
    summary=[]
    for b,g in enumerate(groups):
        r=int(wards[g[0]])
        counts[r]+=1
        block='ABCDE'[r]+str(counts[r]).zfill(3)
        floors=[0,0,0]
        roofs=0
        for i in g:
            code=int(use[i])
            shape=profile=0
            front=1
            if prior[i]==0 and code==0:
                shape=4 if k[i]==2 or era[i]==1 else 2 if len(lots[i])==2 else 3 if lots[i][0][2]>=11 else 1
                # For a sloping lot, put the front door on the closer landing.
                front=int(faces[i])
                profile=(i*37+b*17)%6
                if i in pairs:
                    j=pairs[i]
                    profile=[(2,0),(1,4),(5,3)][(i+j)%3][int(j<i)]
                roofs+=len(lots[i])
            # Pure commercial ground floor with upper occupancy only on smaller mixed sites.
            for a in lots[i]:
                floor=footprint[i]/len(lots[i])
                levels=max(2,min(6,int(a[2]/3.08+.5)))
                mixed=(code==1 and prior[i]==0 and era[i]!=5 and k[i]!=3)
                floors[code]+=floor*(1 if mixed else levels)
                if mixed:floors[0]+=floor*(levels-1)
            rows[i]=[b,code,shape,profile,pairs.get(i,-1)+1,len(lots[i]),front,int(bank[i]<65),int(prior[i]),int(reach[i])]
        summary.append([block,r,[[int(sum(a[g]==j)) for j in range(3)] for a in alternatives],
                        [round(v) for v in floors],roofs,0,round(float(freight[g].mean())),round(float(bank[g].mean()))])
    for r in range(5):
        subset=[a for a in summary if a[1]==r]
        for row,pop in zip(subset,distribute(people[r],[a[3][0] for a in subset])):
            row[5]=pop
            assert row[3][0] or not pop
    assert sum(a[5] for a in summary)+sum(students)==base['pop']
    for i,j in pairs.items():
        assert pairs[j]==i and rows[i][0]==rows[j][0] and rows[i][2] and rows[j][2]
    assert all(sum(row[2][n])==len(g) for row,g in zip(summary,groups) for n in range(3))
    assert all(not row or (row[2]>0)==(prior[i]==0 and use[i]==0) for i,row in enumerate(rows))
    return dict(wards=model['names'],people=people,students=students.tolist(),blocks=summary,rows=rows,
                xy=[[round(float(v),2) for v in a[:6]] for a in p],fixed={str(i+1):s for i,s in fixed.items()},
                roads=chart['roads'],land=chart['land'],profiles=profiles,shapes=shapes,uses=useNames)

def header(db):
    lines=['// Generated by tools/quarters/plan.py from the parcel census. One record per P number.',
           'namespace quarter {','struct Entry {short block; unsigned char style,life; signed char face,reach;};',
           'inline bool before=false;',
           'inline bool active(){return !before&&housing::enabled()&&welfare::enabled();}',
           'constexpr int roofs=%d;'%sum(x[4] for x in db['blocks']),
           'constexpr Entry plan[]={']
    for i in range(0,len(db['rows']),8):
        line=''
        for row in db['rows'][i:i+8]:
            line+='{%d,%d,%d,%d,%d},'%((row[0],row[2],row[3],row[6],row[9]) if row else (-1,0,0,0,0))
        lines.append(line)
    return '\n'.join(lines+['};','}'])+'\n'

if __name__=='__main__':
    args=argparse.ArgumentParser(description=__doc__)
    args.add_argument('survey',type=Path)
    args.add_argument('--write',action='store_true')
    options=args.parse_args()
    db=place(options.survey)
    for dest,txt in [(CITY/'source/quarter_plan.hpp',header(db)),
                     (HERE/'plan.js','window.QUARTERS='+json.dumps(db,ensure_ascii=False,separators=(',',':'))+';\n')]:
        if options.write:dest.write_bytes(txt.encode())
        assert dest.read_text(encoding='utf8')==txt,str(dest)
    print('Blocks',len(db['blocks']),'pairs',sum(bool(x and x[4]) for x in db['rows'])//2)
    for r in range(5):
        blocks=[a for a in db['blocks'] if a[1]==r]
        print(db['wards'][r],len(blocks),np.sum([a[2][1] for a in blocks],0),sum(a[4] for a in blocks))
