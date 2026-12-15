"""Compile the author's route data into the same metre-scale frame for all shots."""
import hashlib, math, json, re, sys
from pathlib import Path

raw = Path(sys.argv[1]).read_bytes()
data = json.loads(raw.decode("utf-8-sig"))
pts = data["points"]
s, n = (pts[k][1:3] for k in data["bridges"]["foot"]["ends"])
e, b = [(x+y)/2 for x,y in zip(s,n)]
a = math.atan2(n[0]-s[0], n[1]-s[1])
sn, cs = math.sin(a), math.cos(a)
def local(x, y):
    return cs*(x-e)-sn*(y-b), sn*(x-e)+cs*(y-b)
out = ['#pragma once', 'namespace survey {', '// sha256 '+hashlib.sha256(raw).hexdigest()]
for name, (_, x, y, h) in pts.items():
    assert re.fullmatch('[a-zA-Z][a-zA-Z0-9]*', name)
    u,v = local(x,y)
    assert all(math.isfinite(f) for f in [u,v,h])
    out.append(f'inline const V {name}({u:.6f}f,{h:.6f}f,{v:.6f}f);')
for name, value in dict(radius=data["water"]["canal"]["radius"], waterWidth=data["water"]["canal"]["width"],
    bridgeWidth=data["bridges"]["foot"]["roadWidth"], fountainRadius=data["water"]["basin"]["radius"],
    e0=e,n0=b,cs=cs,sn=sn).items():
    out.append(f'constexpr float {name}={value:.8f}f;')
for name, route in data['paths'].items():
    assert re.fullmatch('[a-zA-Z][a-zA-Z0-9]*', name)
    assert all(key in pts for key in route)
    out.append("inline const V path_" + name + "[]={" + ",".join(route) + "};")
w = data['water']
for name,value in dict(outer=data['wall']['radius'], moat=w['river']['meanRadius'], moatWidth=w['river']['width'],
                       riverLevel=w['river']['level'], armWidth=w['marketArm']['width'],
                       carriageWidth=data['bridges']['carriage']['roadWidth']).items():
    out.append(f'constexpr float {name}={value:.8f}f;')
out.append('inline const V harbor[]={' + ','.join('V(%.6ff,0,%.6ff)'%local(x,y) for x,y in w['marketArm']['centerline']) + '};')
out.append('}')
Path(sys.argv[2]).open('x',encoding='ascii').write(chr(10).join(out)+chr(10))
