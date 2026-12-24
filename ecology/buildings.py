"""Read original town survey layers. Emit proposals, never observed species."""
import csv
import json
import math
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RES = ROOT / 'resources'
sys.path.insert(0, str(ROOT / 'tools'))
from house_scout import NAMES, bridge_frame, read_book

TRADE = dict(zip(('bakery','milk_cafe','smith','guild','kitchen','bindery','remedies','flowers','orrery'),
                 ('Honey and wheat','Miru - white cat','Hearth and anvil','Merchants balance','Supper bowl',
                  'Park bindery','Mortar and vial','Petals','Starlight instruments')))
SOURCE = {
    'point':'resources/coordinates.json', 'house':'resources/Housebook.csv', 'door':'resources/Doorways.csv',
    'wet':'source/west_plan.hpp', 'terrain':'resources/island_v002.bin',
    'quarters':'tools/quarters/plan.js',
    'manual':'ecology/建築周辺.json','cut':'source/cut_rows.hpp','works':'source/cut_quays.hpp',
    'mill':'source/mill_yard.hpp','craft':'source/craft_court.hpp'
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def layers(path):
    # Island::Source uses little-endian counts, column widths and 32-bit words.
    names = ['vertices','faces','edges','walls','gates','spans','plots','groves','wharves','trace',
             'east','north','west','canal','south','school','postern']
    widths = [3,4,4,4,5,6,9,3,5,4,2,2,2,2,2,2,4]
    tables = {}
    with path.open('rb') as f:
        require(f.read(8) == b'ELNE0002', 'Review the terrain version')
        for name,width in zip(names,widths):
            n,w = struct.unpack('<II',f.read(8))
            require(w == width and n and n*4*w <= path.stat().st_size-f.tell(), name)
            if name in ('vertices','edges','walls','spans','plots','groves','wharves','postern','canal'):
                tables[name] = list(struct.iter_unpack(f'<{w}f',f.read(4*w*n)))
            else:
                f.seek(4*w*n,1)
        require(not f.read(1), 'Unexpected terrain layer')
    edges = []
    vertices = tables.pop('vertices')
    for x,y,_,_ in tables.pop('edges'):
        require(x.is_integer() and y.is_integer() and 0<=x<len(vertices) and 0<=y<len(vertices),'bank indices')
        edges.append(vertices[int(x)][:2]+vertices[int(y)][:2])
    tables['banks'] = edges
    return tables


class Vicinity:
    """Exact distance to nearby line segments, using the table's east/north frame."""
    def __init__(self, segments, radius):
        self.cells = defaultdict(list)
        self.radius = radius
        for x,y,u,v in segments:
            dx,dy = u-x,v-y
            for i in range(self.cell(min(x,u)-radius),self.cell(max(x,u)+radius)+1):
                for j in range(self.cell(min(y,v)-radius),self.cell(max(y,v)+radius)+1):
                    self.cells[i,j].append((x,y,dx,dy,dx*dx+dy*dy))

    @staticmethod
    def cell(x):
        return math.floor(x/40)

    def distance(self,x,y):
        best = math.inf
        for a,b,dx,dy,size in self.cells.get((self.cell(x),self.cell(y)),()):
            s,t = x-a,y-b
            k = max(0,min(1,(s*dx+t*dy)/size)) if size else 0
            best = min(best, math.hypot(s-k*dx,t-k*dy))
        return round(best,1) if best<=self.radius else None


def cut_sites(channel, records):
    """Locate the river houses from the actual navigation polyline and frontage intervals."""
    from bisect import bisect_left
    distances=[0.]
    for a,b in zip(channel,channel[1:]):
        distances.append(distances[-1]+math.dist(a,b))
    origin=channel.index((-1420.,441.))
    def at(s):
        station=distances[origin]+s
        i=bisect_left(distances,station)
        k=(station-distances[i-1])/(distances[i]-distances[i-1])
        return [a+(b-a)*k for a,b in zip(channel[i-1],channel[i])]
    def pin(s,z):
        x,y=at(s)
        a,b=at(s-4)
        dx,dy=at(s+4)
        dx-=a
        dy-=b
        scale=z/math.hypot(dx,dy)
        return x-dy*scale,y+dx*scale
    require(math.dist(at(1605.7),(-520,-789.0659))<.25,'Old course has changed')
    ledger={}
    count=0
    for line,entry in enumerate((ROOT/SOURCE['cut']).read_text(encoding='utf8').splitlines(),1):
        if not entry.strip() or entry.strip().startswith('//'):continue
        m=re.fullmatch(r'\s*\{(\d+),(-?1),(\d+),(true|false),([\d.]+)f\},\s*',entry)
        require(m,'Check cut_rows.hpp line '+str(line))
        start,bank,n=map(int,m.groups()[:3])
        code=f'cut{start}'
        require(code not in ledger and n>0 and records.get(code,{}).get('anchor')=='row',code)
        ledger[code]=[]
        for j in range(n):
            count+=1
            s=start+j*float(m[5])
            # Keep the renderer's original deterministic frontage offsets.
            x=count*431
            x=(x^(x>>16))*0x7feb352d&0xffffffff
            x=(x^(x>>15))*0x846ca68b&0xffffffff
            style=(x^(x>>16))%24
            z=21.86 if m[4]=='true' else 22.35
            if bank<0 and 709<s<740:z=22.8
            note=f"沈砂池から{s:.1f} m、{'左' if bank>0 else '右'}岸。上流から{j+1}軒目。並びの{n}軒で周辺の候補を共有。"
            ledger[code].append((pin(s,bank*(z+.26*(style%3))),note,line,f'C{count:03}'))
    return ledger,pin


def mill_channel(table):
    """Survey the open race in the same frame as the western weir. Clip the pond lip."""
    west=(ROOT / SOURCE['wet']).read_text(encoding='utf8')
    plan=(ROOT / 'source/mill_plan.hpp').read_text(encoding='utf8')
    match=re.search(r'gate=world\(([-.\d]+)f?,([-.\d]+)f?\)',west)
    dims=re.search(r'centre=([-.\d]+),off=([-.\d]+)',plan)
    require(match and dims and 'E*.87178547f-N*.48988784f' in west and
            'subtract(-22,41,-4,4)' in plan and 'subtract(33,41,4,26)' in plan,'Review the mill yard')
    x0,y0=map(float,match.groups())
    s,l=map(float,dims.groups())
    dx,dy=.87178547,-.48988784
    def pin(x,z):
        return (x0+(s+x)*dx-(l+z)*dy,y0+(s+x)*dy+(l+z)*dx)
    def local(x,y):
        return ((x-x0)*dx+(y-y0)*dy-s,(y-y0)*dx-(x-x0)*dy-l)
    def side(a,b,c,d):
        return pin(a,b)+pin(c,d)
    banks=[side(-22,-4,-22,4),side(-22,-4,41,-4),side(-22,4,33,4)]
    lips={}
    for edge in table['banks']:
        (a,b),(c,d)=sorted([local(*edge[:2]),local(*edge[2:])])
        if not 15<b<30 or a>=41 or c<=33:
            banks.append(edge)
            continue
        for x in (33,41):
            if a<=x<=c:
                z=b+(d-b)*(x-a)/(c-a)
                lips[x]=z
                if x==33 and a<x:banks.append(side(a,b,x,z))
                if x==41 and c>x:banks.append(side(x,z,c,d))
    require(len(lips)==2,'Mill channel no longer meets pond')
    banks.extend([side(33,4,33,lips[33]),side(41,-4,41,lips[41])])
    table['banks']=banks
    table['spans'].extend([side(-8.6,-4.5,-8.6,4.5),side(32.5,15.52,41.5,15.52)])
    return pin


def assemble(db, doc):
    pts, world = bridge_frame(RES/'coordinates.json')
    table = layers(RES/'island_v002.bin')
    # Keep the survey bridge inventory separate from the two footbridges.
    original_spans=len(table['spans'])
    mill_pin=mill_channel(table)
    water = Vicinity(table['banks'],35)
    trees = Vicinity(((x,y,x,y) for x,y,_ in table['groves']),20)
    rows = []
    used = set()
    records = doc['places']
    river_rows,river_pin=cut_sites(table['canal'],records)
    layout=(ROOT/'source/cut_plan.hpp').read_text(encoding='utf8')
    stations={k:float(s) for k,s in re.findall(r'(paper|dye)Bank\{([\d.]+)f?,',layout)}
    craft=re.search(r'craftBank\{([\d.]+)f?,[\d.]+f?,-1,([\d.]+)f?\}',layout)
    require(craft,'Review craft court station and right bank setback')
    craft_s,craft_offset=map(float,craft.groups())
    require(set(stations)=={'paper','dye'} and stations['paper']<765<stations['dye'],
            'Review the upstream paper and downstream dye quays')
    shared={}
    ids = {e['id']:e for e in db['entries']}
    for tag,(species,note) in doc['rules'].items():
        require(species in ids and note,tag)
    for code,b in records.items():
        require(re.fullmatch('[A-Za-z][A-Za-z0-9_-]*',code) and b['name'].strip() and b['clear'].strip(),code)
        require(isinstance(b['plan'],dict) and bool(b['plan']) != bool(b.get('pending','').strip()),
                f'{code} needs candidates or a reason to defer')
        site = b.get('site','building_'+code)
        if 'site' not in b:
            require(site not in db['sites'],site)
            db['sites'][site] = b['name']
        require(site in db['sites'] and site!='library',site)
        for species,description in b['plan'].items():
            require(species in ids and description.strip(),code+' '+species)
            ids[species]['records'].append(dict(site=site,state='分布案',building=code,note=description,refs=[]))
    def add(code,name,category,xy,ref,keys=(),detail='',line=0,rowcode=''):
        require(code not in used and len(xy)==2 and all(type(k) in (int,float) and math.isfinite(k) for k in xy),code)
        used.add(code)
        p = records.get(shared.get(code,code))
        x,y = xy
        w,t = water.distance(x,y),trees.distance(x,y)
        if p:
            if category in ('住宅','商店','橋','区画'):
                require(p['anchor']=={'橋':'span','区画':'plot'}.get(category,'house'),code)
            name = p['name']
        else:
            keys = list(keys)
            if category=='橋':
                keys += ['water','edge']
            else:
                if w is not None:keys.append('water')
                if t is not None:keys.extend(['green','damp'])
            keys = list(dict.fromkeys(keys))
            require(keys and all(k in doc['rules'] for k in keys),code)
        rows.append([code,name,category,round(x,1),round(y,1),ref,line,rowcode,w,t,
                     [] if p else keys,detail])
    with (RES/'Doorways.csv').open(encoding='utf-8-sig') as f:
        doors={r['shop']:(i,float(r['ground_x_m']),float(r['ground_z_m']))
               for i,r in enumerate(csv.DictReader(f),2)}
    require(doors.keys()==TRADE.keys(),'Update Doorways and TRADE together')
    for i,h in enumerate(read_book(RES/'Housebook.csv'),2):
        x,z = h['x'],h['z']
        rowcode = f'H{i-1:03}'
        category = '住宅' if h['trade']=='Home' else '商店'
        code = rowcode
        label = NAMES[h['trade']]
        if h['featured']:
            distance,code = min((math.hypot(x-a,z-b),k) for k,(_,a,b) in doors.items())
            require(distance<5 and h['trade']==TRADE[code] and records[code]['anchor']=='door',code)
            category='主店舗'
        elif h['quay']:
            code=f"Q{h['quay']:02}"
            require(records[code]['anchor']=='quay',code)
            category='河岸住宅'
        (e,n),(a,b) = world(x,z),world(x+h['front_x'],z+h['front_z'])
        bearing=math.degrees(math.atan2(a-e,b-n))%360
        aspect=('北','北東','東','南東','南','南西','西','北西')[int((bearing+22.5)//45)%8]
        rules=['low' if h['traffic']>=.65 else 'cut']
        if h['trade'] in ('Petals','Mortar and vial'):
            rules.append('flower')
        elif h['care']<.45 and h['age']>.65:
            rules.append('wall')
        else:
            rules.append('edge' if n<b else 'high')
        detail=f"正面は{aspect}向き。通行 {h['traffic']:.2f}　手入れ {h['care']:.2f}　経年 {h['age']:.2f}"
        if h['featured']:detail+=f"　Doorways {doors[code][0]} 行"
        add(code,label,category,(e,n),'house',rules,detail,i,rowcode)
    require(all(k in used for k in doors),'Unmatched main shop')
    # West local x is downstream, z is the left bank. Label the keeper's entrance.
    plan = (ROOT/'source/west_plan.hpp').read_text(encoding='utf8')
    match = re.search(r'gate=world\(([-.\d]+)f?,([-.\d]+)f?\),pond=world\(([-.\d]+)f?,([-.\d]+)f?\)',plan)
    require(match and 'E*.87178547f-N*.48988784f' in plan,'Review west survey')
    x,y,px,py = map(float,match.groups())
    dx,dy=.87178547,-.48988784
    marks = dict(intake=(x,y),pond=(px,py),keeper=(x-.88*dx-18.125*dy,y-.88*dy+18.125*dx),
                 wharf0=table['wharves'][0][:2],wharf1=table['wharves'][1][:2],
                 postern=table['postern'][0][:2])
    for code, p in records.items():
        pin=p['anchor']
        if code in used or pin in ('span','plot'):continue
        if pin=='row':
            for j,(pos,note,line,label) in enumerate(river_rows[code]):
                key=code if j==0 else f'{code}_{j+1}'
                if j:
                    require(key not in records,key)
                    shared[key]=code
                add(key,None,'古川筋の家',pos,'cut',detail=note,line=line,rowcode=label)
        elif isinstance(pin,dict) and set(pin)=={'mill'}:
            u,z=pin['mill']
            require(-322<=u<=44 and -22<=z<=31,code)
            kind='河岸の工房' if code=='grainMill' else '分水路と工房'
            add(code,None,kind,mill_pin(u,z),'mill',detail='沈砂池の右岸。取水格子から暗渠を通り、水車を回した水が池に戻る。')
        elif isinstance(pin,dict) and set(pin)=={'court'}:
            upstream,inland=pin['court']
            require(abs(upstream)<14 and abs(inland)<12 and p['site']=='oldcut',code)
            x,y=river_pin(craft_s,-craft_offset-inland)
            dx,dy=river_pin(craft_s,1)
            ox,oy=river_pin(craft_s,0)
            add(code,None,'三工房の小広場',(x-upstream*(dy-oy),y+upstream*(dx-ox)),'craft',
                detail=f'古川筋右岸。沈砂池から {craft_s:g} m、舟大工の板場の上手。')
        elif isinstance(pin,dict) and set(pin)=={'bank','local'}:
            # Same tangent frame as WorkBank::point. Offset along a level
            # yard, not along the varying normal of the navigation curve.
            s=stations[pin['bank']]
            along,left=pin['local']
            require(abs(along)<17 and 10<=left<=35 and p['site']=='oldcut',code)
            x,y=river_pin(s,left)
            dx,dy=river_pin(s,1)
            ox,oy=river_pin(s,0)
            kind='河岸の工房' if code in ('paperLoft','dyeHouse') else '古川筋の施設'
            add(code,None,kind,(x+along*(dy-oy),y-along*(dx-ox)),'mill',
                detail=f'古川筋左岸。沈砂池から取水桟橋の基準点まで {s:g} m。')
        elif isinstance(pin,dict) and set(pin)=={'s','left'}:
            require(4<=pin['s']<=1601 and abs(pin['left'])<=60,code)
            add(code,None,'古川筋の施設',river_pin(pin['s'],pin['left']),'works',
                detail=f"沈砂池から{pin['s']} m。流れに向かって{'左' if pin['left']>0 else '右'}岸。")
        elif isinstance(pin,list):
            add(code,None,'施設・街路',pin,'manual',detail='建築周辺の記録に指定した代表点。')
        elif pin in pts:
            add(code,None,'施設・街路',pts[pin][1:3],'point',detail='都市設計の基準点。建物や入口の中心とずれる場合があります。')
        else:
            require(pin in marks,'Unknown or missing anchor: '+code)
            add(code,None,'水門・河港',marks[pin],'wet' if pin in ('intake','pond','keeper') else 'terrain')
    for i,(x,y,u,v,*_) in enumerate(table['spans'][:original_spans],1):
        add(f'BR{i:02}', ('北','東','西','南')[i-1]+'門の外橋' if i<5 else f'水路橋 {i:02}',
            '橋',((x+u)/2,(y+v)/2),'terrain',detail='橋の中央が基準。橋脚は両端でも水際を確認。')
    # The original housebook covers a separate set of hero addresses. Use P numbers
    # for the new residential plots, including paired gables on a single lot.
    plan=json.loads((ROOT/SOURCE['quarters']).read_text(encoding='utf8').split('=',1)[1].strip().rstrip(';'))
    require(len(plan['rows'])==len(table['plots']),'Survey the residential blocks again')
    for i,(x,y,_,_,w,d,height,kind,period) in enumerate(table['plots'],1):
        rules = ['high' if height>=15 else 'edge','cut' if w>=12 else 'low']
        row=plan['rows'][i-1]
        if row and row[2]:
            b,_,style,life,_,count,face,bank,_,_=row
            code=f'P{i:04}'
            require(code not in records and math.dist((x,y),plan['xy'][i-1][:2])<.01,code)
            north=table['plots'][i-1][3]*face
            label=plan['blocks'][b][0]+'・'+plan['shapes'][style]
            label+='（'+plan['profiles'][life]+'）'
            rules=['quarterWet' if bank else 'quarterShade' if north>.35 else 'quarterDry']
            if life==2:rules.append('quarterBox')
            if style==4:rules.append('high')
            if style==2:rules.append('quarterJoint')
            note=f'住宅外観 {count}棟。岸との距離と正面の向きから見た候補。'
            add(code,label,'区画',(x,y),'quarters',rules,note)
            continue
        add(f'P{i:04}', '地形区画', '区画',(x,y),'terrain',rules,f'街区の形成期 {int(period)}　幅 {w:.1f} m　奥行 {d:.1f} m　高さ案 {height:.1f} m')
    require(set(records)<=used,'Missing location: '+str(set(records)-used))
    require(all(p in records for p in pts),'New survey point needs review: '+str(set(pts)-set(records)))
    require(all(k in used for k in ('timber','cargo','postern','westHut','westPond','westWeir')),'West and port inventory')
    # Keep editorial notes in the source JSON. Derived geometry can be regenerated.
    def lines(key):
        return [[round(x,1) for x in p[:4]] for p in table[key]]
    return dict(rows=rows,places=records,shared=shared,rules=doc['rules'],files=SOURCE,
                names={key:[e['name'],e.get('latin','')] for key,e in ids.items()},
                banks=lines('banks'),wall=lines('walls'),spans=lines('spans'))
