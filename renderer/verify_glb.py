"""Read-only checks for the city and its twenty shared architectural meshes. Requires numpy and Pillow."""
from pathlib import Path
from struct import unpack_from
from io import BytesIO
import json
import sys
from PIL import Image
import numpy as np


def test(path, atlas, paint):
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
    tiles_ignis = "standard hearth rug chessrug volume folio logbook notice sketch door oak walnut lime damask wool boards limestone hide brick roof relief balcony azurite chronos provisions stock".split()
    tiles_ignis.extend(("hall_cycle_v001", "homeward_v001", "fortis_v001"))
    court_png = {"ignis_windrose_v001": (1024, 1024), "ignis_passage_v001": (1280, 896),
                 "ignis_clover_v001": (1024, 1024)}
    tiles_ignis.extend(court_png)
    assert len(meshes) == 21 and len(meshes[0]["primitives"]) == 3 + len(tiles_ignis)
    assert len(manifest["images"]) == len(manifest["textures"]) == 2 + len(tiles_ignis)
    assert len(manifest["materials"]) == 3 + len(tiles_ignis)
    assert [p["material"] for p in meshes[0]["primitives"]] == list(range(3+len(tiles_ignis)))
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
    # Preserve the original form indexing in the board and sail checks.
    prims = meshes[0]['primitives'][:3] + [m['primitives'][0] for m in meshes[1:]]
    prims.extend(meshes[0]['primitives'][3:])
    assert meshes[0]['primitives'][2]['material']==2
    assert all(m['primitives'][0]['material']==2 for m in meshes[8:17])
    art = Path(paint).read_bytes()
    img = manifest['images'][1]
    buf = manifest['bufferViews'][img['bufferView']]
    start=buf['byteOffset']
    assert bytes(raw[start:start+buf['byteLength']])==art
    tiles = np.asarray(Image.open(BytesIO(art)).convert('RGB')).reshape(4,384,4,384,3).transpose(0,2,1,3,4).reshape(16,-1,3)
    assert (np.ptp(tiles[:15].astype(float),axis=1).max(axis=1)>10).all()
    assert np.all(tiles[15]==255)
    for j,p in enumerate(prims):
        attr = p["attributes"]
        xyz = read(attr["POSITION"])
        box = manifest["accessors"][attr["POSITION"]]
        assert np.isfinite(xyz).all()
        assert np.allclose(xyz.min(0), box["min"]) and np.allclose(xyz.max(0), box["max"])
        assert len(xyz) == len(read(attr["COLOR_0"]))
        indices = read(p["indices"])
        assert len(indices)%3 == 0 and indices.max() < len(xyz)
        if p['material']==2:
            mat=manifest['materials'][2]
            assert mat['doubleSided'] and mat['pbrMetallicRoughness']['baseColorTexture']['index']==1
            uv=read(attr['TEXCOORD_0'])
            assert len(xyz)==len(uv) and uv.min()>0 and uv.max()<1
            cells=np.floor(uv*4).astype(int)
            tile=cells[:,1]*4+cells[:,0]
            if j==2:
                assert {9,10,11,12,13,14}.issubset(set(tile))
                assert np.ptp(tile[indices.flatten()].reshape(-1,3),axis=1).max()==0
                print('Cloth vertices',len(xyz),'faces',len(indices)//3)
            else:
                sign=j-10
                assert set(tile)=={15,sign}
                mask=tile==sign
                assert mask.sum()>=16
                front=xyz[mask]
                assert (front[:,2]>0).any() and (front[:,2]<0).any()
                # The GLB changes handedness, so the normal of the +Z original points to -Z.
                expect=front[:,:2]*np.stack([-np.sign(front[:,2]),-np.ones(len(front))],axis=1)+.5
                actual=((uv[mask]*4%1)*384-.5)/383
                assert np.max(np.abs(expect-actual))<.00002
                assert np.allclose(np.abs(front[:,2]),.221)
        elif p["material"] >= 3:
            k = p['material'] - 3
            name = tiles_ignis[k]
            mat = manifest['materials'][k+3]
            portrait = name == 'fortis_v001'
            png = portrait or name in court_png
            section = 'Ignis' if png or k<22 else 'Houses' if k<24 else 'Kitchen' if k<26 else 'Dining'
            assert mat['name'] == f'{section} / {name}' and mat['doubleSided']
            assert mat['pbrMetallicRoughness']['baseColorTexture']['index'] == k+2
            tex = manifest['textures'][k+2]
            mapped = k<10 or (k>=20 and name!='ignis_clover_v001')
            assert tex['source'] == k+2 and tex['sampler'] == (1 if mapped else 2)
            wrap=manifest['samplers'][tex['sampler']]
            assert wrap['minFilter']==9987 and wrap['wrapS']==wrap['wrapT']==(33071 if mapped else 33648)
            img = manifest['images'][tex['source']]
            assert img['mimeType']==('image/png' if png else 'image/jpeg')
            b=manifest["bufferViews"][img["bufferView"]]
            data_start=b["byteOffset"]
            encoded=bytes(raw[data_start:data_start+b['byteLength']])
            folder = {'Ignis':'ignis', 'Houses':'air', 'Kitchen':'kitchen', 'Dining':'kitchen'}[section]
            filename = name + ('.png' if png else '.jpg')
            assert encoded == (Path(__file__).resolve().parents[1]/'resources'/folder/filename).read_bytes()
            pixels=Image.open(BytesIO(encoded))
            # The generated paving original has a fourth channel. Both the
            # renderer and glTF use the unassociated RGB as opaque stone.
            if name == 'ignis_windrose_v001':
                assert pixels.mode == 'RGBA' and mat.get('alphaMode', 'OPAQUE') == 'OPAQUE'
            else:
                assert pixels.mode == 'RGB'
            assert min(pixels.size)>=384
            pixels.load()
            uv=read(attr['TEXCOORD_0'])
            assert len(xyz)==len(uv)>0 and np.isfinite(uv).all()
            assert (np.ptp(uv,axis=0)>.1).all()
            if name in court_png:
                assert pixels.size == court_png[name]
                assert (np.ptp(uv, axis=0) > .97).all()
            if portrait:
                assert len(indices) == 6 and pixels.size == (1408,768)
                assert uv[:,0].min()>.26 and uv[:,0].max()<.84
                assert np.isclose(np.ptp(uv[:,0])*1408 / (np.ptp(uv[:,1])*768),1.94/1.88,atol=.003)
                assert xyz[uv[:,1]<.5,1].min()>xyz[uv[:,1]>.5,1].max()
            if mapped:
                assert uv.min()>=0 and uv.max()<=1
                a,b,c=uv[indices.flatten()].reshape(-1,3,2).transpose(1,0,2)
                assert np.all(np.abs((b[:,0]-a[:,0])*(c[:,1]-a[:,1])-(b[:,1]-a[:,1])*(c[:,0]-a[:,0]))>1e-7)
            print('House',name,len(indices)//3,pixels.size)
        elif "TEXCOORD_0" in attr:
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
        raise SystemExit("Provide city.glb, greenery.png and ink.png")
    test(*sys.argv[1:])
