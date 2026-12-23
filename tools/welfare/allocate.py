"""Rebuild the published v002 welfare scenarios. Run without --write to verify."""
import argparse
import json
import math
import sys
from pathlib import Path
from itertools import chain
import numpy as np
import shapely as sh
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components, dijkstra
from scipy.spatial import cKDTree
from scipy.stats import poisson

from households import children, POPS, CAP, YEARS

HERE = Path(__file__).resolve().parent
CITY = HERE.parents[1]
sys.path.insert(0,str(CITY/'ecology'))
sys.path.insert(0,str(CITY.parents[3]/'tools/astrafora-atlas'))
from terrain3d import City, Relief
from buildings import layers

NAMES=['高台と北西旧市街','西河岸と南門','南東低地','北東河岸','織工町の島']
# Index zero in each service is a fixed address in the existing model.
FIXED = np.array([[-141,-458],[-254,-808],[-179,-445]])
TITLES=['坂の診療所','石橋消防詰所','糸星の家']
# Population per location, never add students to the city total.
VISITS=2.4
LIMIT=80*330*.80/VISITS
CELL=20
DISTANCE=[12*60*1.1,(8*60-90)*2.0,0]
WALK=[1.1,2.0,1.1]
READY=[0,90,0]

def graph(xy, edges, cost):
    a,b=edges.T
    return coo_matrix((np.r_[cost,cost], (np.r_[a,b],np.r_[b,a])),
                      shape=(len(xy),len(xy))).tocsr()

def shore(points, polygons):
    which=np.full(len(points),-1)
    for i,p in enumerate(polygons):
        which[sh.covers(p,sh.points(points))]=i
    assert min(which)>=0,points[which<0][:4]
    return which

def coordinates(geom):
    return np.round(np.array(geom.simplify(3).coords),1).tolist()

def topology(town,t,places):
    """20 m planning grid. Service cost only, no simulated carriage physics."""
    land=sorted(sh.get_parts(town.land-town.wet),key=lambda g:-g.area)
    assert len(land)==5
    region=shore(places,land)
    main=sh.union_all([*town.roads.values(),*town.streets,*town.rings,*town.routes.values()])
    street=main.buffer(14)
    grid=np.stack(np.meshgrid(np.arange(-1640,1640,CELL),np.arange(-1680,1400,CELL)),axis=-1)
    xy=grid.reshape(-1,2)
    dry=sh.union_all(land)
    sh.prepare(dry)
    pts=xy[sh.contains_xy(dry,*xy.T)]
    edges=cKDTree(pts).query_pairs(CELL*1.42,output_type='ndarray')
    edges=edges[sh.covers(dry,sh.linestrings(pts[edges]))]
    # Eliminate isolated slivers at the waterline, especially on the estuary.
    _,labels=connected_components(graph(pts,edges,np.ones(len(edges))))
    group=np.argsort(np.bincount(labels))[-5:]
    use=np.isin(labels,group)
    edges=(use.cumsum()-1)[edges[use[edges].all(1)]]
    pts=pts[use]
    blocks=shore(pts,land)
    assert np.all(blocks[edges[:,0]]==blocks[edges[:,1]])
    relief=Relief(town)
    z=relief.sample(pts)
    length=np.linalg.norm(np.diff(pts[edges],axis=1)[:,0],axis=1)
    slope=np.abs(z[edges[:,0]]-z[edges[:,1]])/length
    sh.prepare(street)
    lanes=sh.contains_xy(street,*pts[edges].mean(axis=1).T)
    # Off-axis travel models back lanes and courtyards; a grid cell can
    # represent several frontages. Water crossings are explicit edges only.
    cost=length*np.where(lanes,1.,1.23)*(1+np.minimum(.75,slope*2.))
    local=graph(pts,edges,cost)
    assert connected_components(local)[0]==5
    nodes=np.zeros(len(places),int)
    for i in range(5):
        ids=np.flatnonzero(blocks==i)
        nodes[region==i]=ids[cKDTree(pts[ids]).query(places[region==i])[1]]
    last=np.linalg.norm(places-pts[nodes],axis=1)*1.23
    # Exclude the four exterior approaches. Join the two halves of the
    # eastern dog-leg and put back the two bespoke stone bridges.
    decks=[np.reshape(s[:4],(2,2)) for s in t['spans'][4:-2]]
    decks+=[np.array([t['spans'][-2][:2],t['spans'][-1][:2],t['spans'][-1][2:4]]),
            np.array([town.points['bridgeN'],town.points['bridgeS']]),np.array([[0,-925],[0,-965]])]
    links=[];fees=[]
    tree=cKDTree(pts)
    for deck in decks:
        aa,bb=deck[0],deck[-1]
        u=(bb-aa)/np.linalg.norm(bb-aa)
        _,(a,b)=tree.query([aa-u*12,bb+u*12])
        # The elbow crosses a re-entrant canal and returns to the same island.
        if len(deck)==3:assert blocks[a]==blocks[b]==4
        else:assert blocks[a]!=blocks[b],(aa,bb,blocks[a],blocks[b])
        links.append([a,b])
        # 12 effective metres for turning onto the bridge.
        fees.append(12+sh.LineString(deck).length+np.linalg.norm(pts[a]-aa)+np.linalg.norm(pts[b]-bb))
    full=graph(pts,np.vstack([edges,links]),np.r_[cost,fees])
    assert connected_components(full)[0]==1
    chart=dict(land=[coordinates(g.exterior) for g in land],
               roads=[coordinates(g) for g in [*town.roads.values(),*town.streets,*town.rings,*town.routes.values()]],
               bridges=[np.round(d,1).tolist() for d in decks])
    return local,full,region,nodes,last,chart,street,relief

def survey():
    town=City(CITY.parents[1]/'01_Novel/settings/舞台設定/アストラフォラ都市設計_v002')
    t=layers(CITY/'resources/island_v002.bin')
    plots=np.array(t['plots'])
    dorms=np.array([town.points[s] for s in ['ignis','azurite','chronos']])
    places=np.vstack([FIXED,dorms,plots[:,:2]])
    local,full,region,nodes,last,chart,street,relief=topology(town,t,places)
    a=plots[:,:2]
    w,d,h,k,stage=plots[:,4:].T
    # Larger houses get more weight; shops, industrial premises and estates
    # have only part of their footprint available for residential use.
    weight=w*d*np.clip(np.floor(h/3.3),2,5)*np.choose(k.astype(int)-2,[.46,.73,1.])
    weight*=np.where(stage==5,.72,1.)
    exposed=weight*np.where(stage==5,1.75,1.)*np.where(k==3,1.32,1.)
    # Never replace an authored street or a service entrance.
    margins=dict(clock=166,gate=110,quad=205,station=82,market=105,
                 council=114,sanctuary=112,ignis=146,azurite=142,chronos=143,
                 basin=192,artisan=89,north=250,east=66,westgate=72,west=84)
    mask=(w>12.6)&(d>14.3)&(np.abs(a[:,0])>49)
    for key,r in margins.items():
        if key in town.points:mask&=np.linalg.norm(a-town.points[key],axis=1)>r
    # Use the candidate's underlying parcel even where farHome splits the gable.
    pts=sh.points(a)
    reserved=sh.union_all(list(town.routes.values())).buffer(51)
    mask&=~sh.intersects(reserved,pts)
    mask&=np.linalg.norm(a,axis=1)>157
    mask&=np.linalg.norm(a-[-1130,-210],axis=1)>97
    mask&=np.linalg.norm(a-[1338,69],axis=1)>90
    mask&=np.linalg.norm(a-[-515,1214],axis=1)>162
    mask&=np.linalg.norm(a-[-413,1218],axis=1)>132
    # Avoid large crossfalls; keep candidates distributed in both alleys
    # and main streets. Choose one broad parcel per 92m cell.
    dh=relief.sample(a+plots[:,2:4]*6)-relief.sample(a-plots[:,2:4]*6)
    mask&=np.abs(dh)<1.15
    score=w+.3*d-np.abs(dh)-.02*sh.distance(pts,street)
    used=set()
    candidates=[]
    for j in np.argsort(-score):
        key=(*np.floor(a[j]/92),region[j+6])
        if mask[j] and key not in used:
            used.add(key)
            candidates.append(j+6)
    candidates=np.r_[:3,candidates]
    def solve(net):
        return (dijkstra(net,directed=True,indices=nodes[candidates])[:,nodes[3:]]+
                last[candidates,None]+last[None,3:]).astype(np.float32)
    isolated,normal=map(solve,[local,full])
    assert np.array_equal(np.isfinite(isolated),region[candidates,None]==region[None,3:])
    assert np.isfinite(normal).all()
    print('Survey',len(a),'plots,',len(candidates),'sites,',len(chart['bridges']),'bridges',flush=True)
    chart['plots']=np.round(places[3:],0).astype(int).tolist()
    chart['wards']=region[3:].tolist()
    return dict(chart=chart,region=region[3:],xy=places[candidates],ids=candidates-6,
                ward=region[candidates],local=isolated,normal=normal,plots=plots,
                homes=weight,exposed=exposed)

def share(values,weights):
    return round(100*float(np.average(values,weights=weights)),2)

def q95(cost,weights):
    order=np.argsort(cost)
    index=np.searchsorted(np.cumsum(weights[order]),.95*weights.sum())
    return round(float(cost[order[index]])/60,2)

def match(cost,w,capacity):
    """Assign remote households first, splitting only at an office's ceiling."""
    order=np.argsort(cost,axis=0,kind='stable')
    ids=np.arange(len(w))
    nearest=cost[order[0],ids]
    regret=cost[order[1],ids]-nearest
    spare=np.full(len(cost),float(capacity))
    chosen=order[0].copy()
    dist=[];weight=[]
    for j in np.argsort(-regret,kind='stable'):
        need=w[j]
        major=0.
        for i in order[:,j]:
            if spare[i]<=1e-9:continue
            assert np.isfinite(cost[i,j])
            take=min(need,spare[i])
            if take>major:
                major=take
                chosen[j]=i
            spare[i]-=take
            need-=take
            weight.append(take)
            dist.append(cost[i,j])
            if need<1e-8:break
        assert need<1e-7
    assert np.isclose(sum(weight),w.sum())
    return np.array(dist),np.array(weight),chosen,capacity-spare

def dispatch(cost,fire,pop):
    # One crew per post at a time. A busy crew is unavailable for 90 min.
    rng=np.random.default_rng(73310+pop)
    n=rng.poisson(pop*.003*40)
    times=np.sort(rng.uniform(0,365*24*60*40,n))
    calls=rng.choice(len(fire),n,p=fire/fire.sum())
    pref=np.argsort(cost,axis=0)
    free=np.zeros(len(cost))
    delays=[];backup=missed=0
    for t,j in zip(times,calls):
        for k in pref[:,j]:
            if not np.isfinite(cost[k,j]):break
            if free[k]<=t:
                backup+=int(k!=pref[0,j])
                delays.append(cost[k,j])
                free[k]=t+90
                break
        else:missed+=1
    return dict(calls=int(n),backup=backup,missed=missed,
                in8=round(float(100*np.sum(np.array(delays)<=480)/n),2))

def scenario(d,pop,prior=None):
    dem=children(pop)
    w=np.r_[[500]*3,d['homes']*(pop-1500)/d['homes'].sum()]
    fire=np.r_[[500]*3,d['exposed']*(pop-1500)/d['exposed'].sum()]
    region,ward=d['region'],d['ward']
    people=np.bincount(region,weights=w)
    assert abs(sum(w)-pop)<1e-5
    hard=children(pop,1.6,1.5)
    for trial in (dem,hard):
        # With bridges closed, provision the 95th percentile census
        # independently on each island before applying the city reserve.
        trial['byWard']=[max(1,math.ceil(poisson.ppf(.95,trial['mean']*n/pop)/CAP)) for n in people]
        trial['districtUnits']=max(sum(trial['byWard']),trial['units'])
    choice=[[i] for i in range(3)] if prior is None else [list(v) for v in prior]
    bank=d['local']
    def quota(service,r):
        if service==0:return math.ceil(people[r]/LIMIT)
        if service==1:return 1
        # Local reserve: at least a house in each region. Approximate single
        # monthly census by Poisson thinning, plus a whole-city peak test.
        return dem['byWard'][r]
    for service in (1,0,2):
        demand=fire if service==1 else w
        for r in range(5):
            residents=region==r
            space=np.flatnonzero(ward==r)
            if service==1:
                # Only large gables can fit twin doors.
                space=space[(d['plots'][d['ids'][space],4]>=15.3)|(space==1)]
            weights=demand[residents]
            dist=bank[space][:,residents]
            assigned=[i for i in choice[service] if ward[i]==r]
            best=bank[assigned][:,residents].min(0) if assigned else np.full(len(weights),9000.)
            reach=DISTANCE[service]
            while len(assigned)<quota(service,r) or (reach and np.average(best<=reach,weights=weights)<.95):
                other=list(chain(*choice))
                sep=cKDTree(d['xy'][other]).query(d['xy'][space])[0]
                feasible=sep>=69
                if service==2:
                    near=np.min(bank[choice[0]][:,d['ids'][space]+3],axis=0)
                    feasible&=near<770
                assert feasible.any(),(r,service)
                loss=np.minimum(best,dist)
                # Minimise the weighted travel burden and the long tail.
                penalty=loss+2.7*np.maximum(loss-(reach or 650)*.76,0)
                if reach:penalty+=.63*reach*(loss>reach)
                score=np.sum(penalty*weights,axis=1)
                score[~feasible]=np.inf
                z=np.argmin(score)
                best=loss[z]
                item=int(space[z])
                choice[service].append(item)
                assigned.append(item)
    assert len(choice[2])==dem['districtUnits']
    assert len(set(chain(*choice)))==sum(map(len,choice))
    sites=[]
    colors=['診療所','消防詰所','孤児園']
    for service,ids in enumerate(choice):
        ss=[]
        for j,i in enumerate(ids):
            index=int(d['ids'][i])
            name=TITLES[service] if not j else NAMES[ward[i]]+'・'+colors[service]+str(j+1)
            xy=np.round(d['xy'][i],1).tolist()
            ss.append(dict(plot=index,xy=xy,ward=int(ward[i]),name=name))
        sites.append(ss)
    views=[]
    for mode in ['normal','local']:
        indices=[]
        for s,ids in enumerate(choice):
            cost=d[mode][ids]/WALK[s]+READY[s]
            weight=fire if s==1 else w
            closest=cost.min(0)
            which=cost.argmin(0)
            actual=closest
            allocation=weight
            load=np.bincount(which,weights=weight,minlength=len(ids))
            if s==0:actual,allocation,which,load=match(cost,w,LIMIT)
            meta=dict(p95=q95(actual,allocation),near95=q95(closest,weight),
                      load=np.round(load*([VISITS/330,.003,dem['mean']/pop][s]),2).tolist(),
                      owner=which.tolist(),mins=np.minimum(255,np.ceil(cost[which,np.arange(len(weight))]/6)).astype(int).tolist())
            if s<2:
                meta['rate']=share(actual<=[720,480][s],allocation)
                meta['near']=share(closest<=[720,480][s],weight)
                meta['original']=share(cost[0]<=[720,480][s],weight)
            if s==1:meta.update(dispatch(cost,fire,pop))
            indices.append(meta)
        views.append(indices)
    nh=[len(g) for g in choice]
    print(pop,nh,[[q95v['p95'] for q95v in view] for view in views],flush=True)
    rows=[]
    for r,num in enumerate(people):
        rows.append([round(float(num)),*[int(sum(ward[ids]==r)) for ids in choice],
                     round(float(dem['mean']*num/pop),2)])
    return dict(pop=pop,sites=sites,wards=rows,views=views,house=dem,
                stress=hard),choice

def validate(record,chart):
    """Guard the interactive map and the capacity assumptions after replotting."""
    sites=record['sites']
    assert len(record['wards'])==len(NAMES)
    assert all(min(r[1:4])>=1 for r in record['wards'])
    for k,group in enumerate(sites):
        assert sum(row[k+1] for row in record['wards'])==len(group)
    for closed,view in enumerate(record['views']):
        for k,service in enumerate(view):
            assert len(service['owner'])==len(service['mins'])==len(chart['plots'])
            assert len(service['load'])==len(sites[k])
            if closed:
                assert all(sites[k][j]['ward']==r for j,r in zip(service['owner'],chart['wards']))
        # Public loads are rounded to two decimal places.
        assert max(view[0]['load'])<=LIMIT*VISITS/330+1e-6
        for k,rate in enumerate([VISITS/330,.003,record['house']['mean']/record['pop']]):
            assert abs(sum(view[k]['load'])-record['pop']*rate)<len(sites[k])*.0051
    for trial in [record['house'],record['stress']]:
        assert trial['p50']<=trial['p95']<=trial['p99']<=trial['raw']*CAP
        assert trial['overflow']==sorted(trial['overflow'],reverse=True)
        assert trial['districtUnits']>=sum(trial['byWard'])

def result():
    d=survey()
    scenarios=[]
    initial=None
    for pop in POPS:
        record,used=scenario(d,pop,initial if pop==380000 else None)
        validate(record,d['chart'])
        if pop==203000:initial=used
        if pop==380000:
            assert all(b[:len(a)]==a for a,b in zip(initial,used))
        scenarios.append(record)
    return dict(names=NAMES,chart=d['chart'],cases=scenarios,years=YEARS)

def header(data):
    out=['// Generated by tools/welfare/allocate.py from the v002 survey.',
         '// One line per converted survey parcel. Core addresses remain in care_plan.hpp.']
    for k,group in enumerate(data['cases'][0]['sites']):
        for j,item in enumerate(group[1:],1):
            x,y=item['xy']
            out.append('    {%s, %s, %s, %s, %.1ff, %.1ff},'%(item['plot'],k,item['ward'],j+1,x,y))
    return '\n'.join(out)+'\n'

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write',action='store_true')
    args=parser.parse_args()
    data=result()
    files={HERE/'survey.js':'window.WELFARE='+json.dumps(data,ensure_ascii=False,separators=(',',':'),allow_nan=False)+';\n',
           CITY/'source/welfare_sites.hpp':header(data)}
    for f,t in files.items():
        if args.write:f.write_text(t,encoding='utf8',newline='\n')
        if f.read_text(encoding='utf8')!=t:raise ValueError(f'Stale {f}')

if __name__=='__main__':main()
