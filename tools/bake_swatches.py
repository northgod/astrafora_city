"""Bake the render copies and generate matching C++ and RC indices."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from hashlib import sha256
import json
import re
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
folder = root / "resources/weaves_v001"
rows = json.loads((folder / "provenance.json").read_bytes())
target = Path(sys.argv[1]).resolve()
assert target.parent == (root / "tmp").resolve() and re.fullmatch(r"build_r[0-9]{2,3}",target.name)
assert len(rows) == len(set(t["id"] for t in rows)) == 120
heroes = set("beech scullery huck plate tin barley post spines pole cloth rush bark ring bond".split())
cache = root / "tmp" / "swatch_cache_r01"
cache.mkdir(exist_ok=True)
assert cache.resolve().parent == target.parent
version = subprocess.check_output(["magick","-version"]).splitlines()[0]

def bake(t):
    name = t["id"]
    assert re.fullmatch("[a-z_]+",name)
    src = (folder / t["asset"]).resolve()
    assert folder in src.parents
    digest = sha256(src.read_bytes()).hexdigest()
    if digest != t["asset_sha256"]:
        raise ValueError(name+" asset hash")
    size = 1024 if name.startswith("sign_") or name in heroes else 512
    cut = t["surface"] in ("透過","黒地")
    suffix = ".png" if cut else ".jpg"
    args = ["-limit","thread","1","-resize",str(size)+"x"+str(size),"-strip"]
    args += ["-depth","8"] if cut else ["-alpha","off","-sampling-factor","4:4:4","-quality","94"]
    key = sha256(version+str((digest,args,suffix)).encode()).hexdigest()
    cached = cache / (key+suffix)
    out = target / ("sw_"+name+suffix)
    check = cache / (key+".sha256")
    if check.is_file() and cached.is_file() and sha256(cached.read_bytes()).hexdigest()==check.read_text("ascii"):
        out.write_bytes(cached.read_bytes())
    else:
        subprocess.run(["magick", str(src), *args, str(out)],check=True)
        data = out.read_bytes()
        cached.write_bytes(data)
        check.write_text(sha256(data).hexdigest(),encoding="ascii")
    return out.name

with ThreadPoolExecutor(5) as pool:
    images = list(pool.map(bake,rows))
with (target/"swatches.rc").open("w",encoding="ascii") as rc, (target/"swatches.hpp").open("w",encoding="ascii") as h:
    print("#pragma once\nnamespace sw {\nenum Id : int {",file=h)
    for i,(name,t) in enumerate(zip(images,rows)):
        print(f'{500+i} RCDATA "{name}"',file=rc)
        print(f'    {t["id"]} = loom::Total + {i},',file=h)
    print("    End\n};\nconstexpr int First=loom::Total;",file=h)
    for fn,field,rule in [("tiled","type","tile"),("black","surface","黒地"),("cutout","surface","透過")]:
        print("inline bool "+fn+"(int id){switch(id){",file=h)
        for t in rows:
            if t[field]==rule:
                print("case "+t["id"]+":",file=h)
        print("return true;default:return false;}}",file=h)
    print('inline const char* const names[] = {',file=h)
    for t in rows:
        print('    "' + t["id"] + '",', file=h)
    print('};',file=h)
    print('inline int target=-1,choice=-1;',file=h)
    print('inline int sourceId(int i){return i==target?choice:i;}',file=h)
    print("}",file=h)
print("Swatches",len(images),"packed bytes",sum((target/n).stat().st_size for n in images))
