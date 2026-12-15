"""Read-only checks for the two city GLBs. Requires numpy and Pillow."""
from pathlib import Path
from struct import unpack_from
from io import BytesIO
import json
import sys
from PIL import Image
import numpy as np


def test(path, atlas=None):
    data = Path(path).read_bytes()
    magic, version, length, n, tag = unpack_from("<4s4I", data)
    assert (magic, version, length, tag) == (b"glTF", 2, len(data), 0x4e4f534a)
    manifest = json.loads(data[20:20+n])
    length, tag = unpack_from("<II", data, 20+n)
    raw = memoryview(data)[28+n:]
    assert length == len(raw) == manifest["buffers"][0]["byteLength"] and tag == 0x004e4942
    for b in manifest["bufferViews"]:
        off = b.get("byteOffset", 0)
        assert off % 4 == 0 and off + b["byteLength"] <= length

    def read(index):
        a = manifest["accessors"][index]
        b = manifest["bufferViews"][a["bufferView"]]
        dtype = {5121: "u1", 5125: "<u4", 5126: "<f4"}[a["componentType"]]
        cols = {"VEC3": 3, "VEC4": 4, "VEC2": 2, "SCALAR": 1}[a["type"]]
        off = a.get("byteOffset", 0)
        x = np.frombuffer(raw, dtype, count=a["count"]*cols, offset=b.get("byteOffset", 0)+off)
        assert off + x.nbytes <= b["byteLength"]
        return x.reshape(-1, cols)

    vertices = faces = 0
    prims = manifest["meshes"][0]["primitives"]
    assert len(prims) == (2 if atlas else 1)
    for p in prims:
        attr = p["attributes"]
        xyz = read(attr["POSITION"])
        box = manifest["accessors"][attr["POSITION"]]
        assert np.isfinite(xyz).all()
        assert np.allclose(xyz.min(0), box["min"]) and np.allclose(xyz.max(0), box["max"])
        assert len(xyz) == len(read(attr["COLOR_0"]))
        indices = read(p["indices"])
        assert len(indices)%3 == 0 and indices.max() < len(xyz)
        if "TEXCOORD_0" in attr:
            mat = manifest["materials"][p["material"]]
            assert mat["doubleSided"] and mat["alphaMode"] == "MASK"
            tex = mat["pbrMetallicRoughness"]["baseColorTexture"]["index"]
            img = manifest["images"][manifest["textures"][tex]["source"]]
            b = manifest["bufferViews"][img["bufferView"]]
            off = b["byteOffset"]
            png = bytes(raw[off:off+b["byteLength"]])
            assert png == Path(atlas).read_bytes()
            rgba = np.asarray(Image.open(BytesIO(png)))
            assert rgba.shape == (1280, 1280, 4) and set(np.unique(rgba[..., 3])) == {0, 255}
            coverage = (rgba[..., 3] > 0).reshape(4,320,4,320).mean((1,3))
            assert (coverage > 0.02).all() and (coverage < 0.95).all()
            uv = read(attr["TEXCOORD_0"])
            assert len(xyz) == len(uv) and uv.min() > 0 and uv.max() < 1
            pixels = uv.reshape(-1,4,2)*1280-.5
            assert np.allclose(pixels-pixels[:,2:3], [[0,319],[319,319],[0,0],[319,0]], atol=.001)
            cells = np.rint(pixels[:,2]/320).astype(int)
            assert np.allclose(cells*320,pixels[:,2],atol=.001)
            assert len(set(map(tuple, cells))) == 16
            assert np.array_equal(indices.reshape(-1,6), np.arange(0,len(uv),4)[:,None]+[0,1,2,3,2,1])
            print("Atlas coverage (%)", np.round(100*coverage).astype(int).tolist())
            print("Patches", len(cells), "Tile use", np.bincount(4*cells[:,1]+cells[:,0]).tolist())
        vertices += len(xyz)
        faces += len(indices)//3
    print(path, "vertices", vertices, "triangles", faces, "bytes", len(data))
    return np.array([vertices,faces,len(data)])


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit("Provide the previous GLB, new GLB and atlas PNG")
    before = test(sys.argv[1])
    after = test(sys.argv[2], sys.argv[3])
    assert (after < before).all()
    print("Reduction (%)", np.round(100*(1-after/before), 2))
