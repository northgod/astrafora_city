"""Bake the render copies and generate matching C++ and RC indices."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from hashlib import sha256
import json
import re
import subprocess
import sys

from swatch_bundle import codec, index, restore

root = Path(__file__).resolve().parents[1]
folder = root / "resources/weaves_v001"
catalog = (folder / "provenance.json").read_bytes()
rows = json.loads(catalog)
mode = sys.argv[2].lower() if len(sys.argv) > 2 else "mixed"
target = Path(sys.argv[1]).resolve()
assert target.parent == (root / "tmp").resolve() and re.fullmatch(r"build_r[0-9]{2,3}",target.name)
assert len(rows) == len(set(t["id"] for t in rows)) == 120
heroes = set("beech scullery huck plate tin barley post spines pole cloth rush bark ring bond".split())
cache = root / "tmp" / "swatch_cache_r01"
cache.mkdir(exist_ok=True)
assert cache.resolve().parent == target.parent
if mode != "restore":
    version = subprocess.check_output(["magick","-version"]).splitlines()[0]
if mode in ("mixed", "bc7"):
    from importlib.metadata import version as package_version
    try:
        import ispc_texcomp as bc
    except ImportError as exc:
        raise SystemExit("Mixed/BC7 needs ispc_texcomp==1.0.1. See tools/TEXTURE_LIBRARY.md") from exc
    if package_version("ispc_texcomp") != "1.0.1":
        raise RuntimeError("Use ispc_texcomp==1.0.1")
    recipe = sha256(Path(__file__).read_bytes() + Path(__file__).with_name("swatch_pixels.cpp").read_bytes()).digest()


def compress(row, path, size, fmt):
    alpha = {"透過":"alpha", "黒地":"black"}.get(row["surface"], "opaque")
    key = sha256(recipe + path.read_bytes() + alpha.encode() + bytes([fmt])).hexdigest()
    packed = cache / (key+".bc")
    digest = cache / (key+".hash")
    if packed.exists() and digest.exists() and sha256(packed.read_bytes()).hexdigest() == digest.read_text():
        return packed
    raw = subprocess.check_output([str(target/"pixels.exe"), str(path), alpha])
    profile = bc.BC7EncSettings.from_profile("basic" if alpha == "opaque" else "alpha_basic")
    # Header: ASW1, codec, log2(width), has alpha, reserved, original RGBA mean.
    data = bytearray(b"ASW1" + bytes([fmt, size.bit_length()-1, alpha != "opaque", 0]) + raw[-4:])
    pos = 0
    while size:
        level = raw[pos:pos+size*size*4]
        pos += size*size*4
        if size < 4:
            level = b"".join(level[4*i:4*i+4] for y in range(4) for x in range(4)
                             for i in [min(y,size-1)*size+min(x,size-1)])
        side = max(size, 4)
        pixels = bc.RGBASurface(level, side, side)
        count = side*side//(2 if fmt == 1 else 1)
        # The BC1 wrapper may reserve a full byte per pixel. Only half is payload.
        block = bc.compress_blocks_bc1(pixels) if fmt == 1 else bc.compress_blocks_bc7(pixels, profile)
        if len(block) < count:
            raise ValueError("Truncated BC stream")
        data += block[:count]
        size //= 2
    if pos != len(raw):
        raise ValueError("Bad WIC mip chain")
    packed.write_bytes(data)
    digest.write_text(sha256(data).hexdigest(),encoding="ascii")
    return packed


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
    check = cache / (key+".sha256")
    if not (check.is_file() and cached.is_file() and sha256(cached.read_bytes()).hexdigest()==check.read_text("ascii")):
        subprocess.run(["magick", str(src), *args, str(cached)],check=True)
        check.write_text(sha256(cached.read_bytes()).hexdigest(),encoding="ascii")
    fmt = codec(t, mode)
    return compress(t, cached, size, fmt) if fmt else cached


images = [f"sw_{i}.bin" for i in range(len(rows))]
if mode == "restore":
    mode = restore(root/"Astrafora.exe", json.loads((root/"release.json").read_bytes()), catalog, target)
else:
    with ThreadPoolExecutor(5) as pool:
        paths = list(pool.map(bake,rows))
    images = ["../swatch_cache_r01/"+path.name for path in paths]
    (target/"swatches.json").write_bytes(index(mode, catalog, paths))
print("Texture mode", mode)
with (target/"swatches.rc").open("w",encoding="ascii") as rc, (target/"swatches.hpp").open("w",encoding="ascii") as h:
    print('499 RCDATA "swatches.json"',file=rc)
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
