"""Read-only checks for the city and its twenty shared architectural meshes. Requires numpy and Pillow."""
from pathlib import Path
from struct import unpack_from
from io import BytesIO
import json
import sys
from PIL import Image
import numpy as np


def test(path, atlas):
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
    meshes = manifest["meshes"]
    assert len(meshes) == 21 and len(meshes[0]["primitives"]) == 2
    assert len(set(m["name"] for m in meshes[1:])) == 20
    assert all(len(m["primitives"]) == 1 for m in meshes[1:])
    nodes = manifest["nodes"]
    assert manifest["scenes"][manifest["scene"]]["nodes"] == [0]
    assert nodes[0]["mesh"] == 0 and nodes[0]["children"] == list(range(1, len(nodes)))
    matrices = np.asarray([n["matrix"] for n in nodes[1:]]).reshape(-1,4,4).transpose(0,2,1)
    assert np.isfinite(matrices).all() and np.all(matrices[:,3] == [0,0,0,1])
    axes = matrices[:,:3,:3]
    assert (np.linalg.det(axes) > 0).all()
    axes = axes / np.linalg.norm(axes, axis=1, keepdims=True)
    assert np.allclose(axes.transpose(0,2,1) @ axes, np.eye(3), atol=1e-5)
    assert np.allclose(axes[:,:,1], [0,1,0])
    copies = np.bincount([n["mesh"] for n in nodes])
    assert len(copies) == len(meshes) and copies[0] == 1 and (copies > 0).all()
    # Each shop uses one arm and one blade. Other wall medallions can also
    # reuse the blade, so origins are tested geometrically as well as by count.
    idx = np.array([n["mesh"] for n in nodes[1:]])
    arms = matrices[idx == 17]
    boards = matrices[(idx >= 8) & (idx <= 16)]
    assert len(arms) > 0 and len(boards) >= len(arms)
    centres = arms[:,:3,3] + axes[idx == 17,:,0] * .51
    centres[:,1] -= .647
    expected = boards[:,:3,3]
    distances = np.linalg.norm(centres[:,None,:] - expected[None,:,:],axis=-1)
    assert (distances.min(1) < .002).all()
    assert len(set(distances.argmin(1))) == len(arms)
    print("Paired signs and arms", len(arms))
    tri_counts = [sum(manifest["accessors"][p["indices"]]["count"]//3
                      for p in m["primitives"]) for m in meshes]
    print("Copies", copies[1:].tolist(), "stored ornament tris", sum(tri_counts[1:]),
          "expanded ornament tris", np.dot(tri_counts[1:], copies[1:]))
    prims = [p for m in meshes for p in m["primitives"]]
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
    if len(sys.argv) != 3:
        raise SystemExit("Provide city.glb and atlas.png")
    test(sys.argv[1], sys.argv[2])
