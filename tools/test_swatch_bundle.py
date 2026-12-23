"""Run with python -B tools/test_swatch_bundle.py [path to a built Astrafora.exe]."""
from hashlib import sha256
from pathlib import Path
import json
import sys
import unittest
from unittest.mock import patch

import archive

from swatch_bundle import codec, restore

ROOT = Path(__file__).resolve().parents[1]
CATALOG = (ROOT / "resources/weaves_v001/provenance.json").read_bytes()
ROWS = json.loads(CATALOG)
EXE = Path(sys.argv.pop(1)) if __name__ == '__main__' and len(sys.argv)>1 and not sys.argv[1].startswith('-') else None


class SwatchTests(unittest.TestCase):
    def test_modes(self):
        self.assertEqual(len(ROWS), 120)
        self.assertEqual(sum(codec(r, "mixed")==7 for r in ROWS), 29)
        for row in ROWS:
            self.assertEqual(codec(row, "bc7"), 7)
            self.assertEqual(codec(row, "standard"), 0)
            if row["surface"] in ("透過", "黒地") or row["id"].startswith("sign_"):
                self.assertEqual(codec(row, "mixed"), 7)
        with self.assertRaises(ValueError):
            codec(ROWS[0], "unknown")

    def test_river_catalog_and_source_archive(self):
        # Exercise the path list without writing a tag, archive or temporary files.
        folder = ROOT / archive.RIVER
        manifest = json.loads((folder/"provenance.json").read_bytes())
        self.assertEqual([(r["row"],r["species"]) for r in manifest["rows"]],
                         list(enumerate(["Trout","Roach","Perch","Gudgeon"])))
        if not (folder/"originals").exists():
            return  # A restored ZIP intentionally omits the tagged originals.
        files = {n:(folder/manifest[n]).read_bytes() for n in ("source","prompt")}
        self.assertEqual(files["source"][16:24], (2048).to_bytes(4,"big")*2)
        prefix = "test:"+archive.RIVER
        tree = {"test":["resources","source"], "test:resources":["weaves_v001","river_fish","kitchen"],
                "test:resources/kitchen":["originals","provenance.json"],
                prefix:["README.md","provenance.json","originals"],
                prefix+"/originals":[Path(manifest[n]).name for n in files]+["unrelated.png"]}
        blobs = {prefix+"/"+manifest[n]:data for n,data in files.items()}
        blobs[prefix+"/provenance.json"] = json.dumps(manifest).encode()
        def pretend(op,*args):
            if op=="ls-tree":
                return b"".join(n.encode()+b"\0" for n in tree[args[-1]])
            if op=="show":
                return blobs[args[0]]
            self.assertEqual(op,"archive")
            return args
        with patch.object(archive,"git",side_effect=pretend):
            paths = archive.source_zip("test",True)
            self.assertIn(archive.RIVER+"/provenance.json",paths)
            self.assertIn(archive.RIVER+"/originals/unrelated.png",paths)
            self.assertNotIn(archive.RIVER,paths)
            self.assertNotIn(archive.RIVER+"/"+manifest["source"],paths)
            visitors = "test:"+archive.VISITORS
            tree[prefix].append("visitors_v001")
            tree[visitors] = ["provenance.json", "visitors.png", "visitors.png.prompt.txt", "another.png"]
            blobs[visitors+"/visitors.png"] = b"pixels"
            blobs[visitors+"/visitors.png.prompt.txt"] = b"prompt"
            blobs[visitors+"/provenance.json"] = json.dumps({
                "sha256":sha256(b"pixels").hexdigest(),
                "prompt_sha256":sha256(b"prompt").hexdigest()}).encode()
            paths = archive.source_zip("test", True)
            self.assertIn(archive.VISITORS+"/provenance.json", paths)
            self.assertIn(archive.VISITORS+"/another.png", paths)
            self.assertNotIn(archive.VISITORS+"/visitors.png", paths)
            self.assertNotIn(archive.VISITORS+"/visitors.png.prompt.txt", paths)
            blobs[visitors+"/visitors.png"] = b"changed"
            with self.assertRaisesRegex(ValueError,"Incomplete visitor atlas"):
                archive.source_zip("test",True)
            blobs[prefix+"/"+manifest["source"]] = files["source"][:-1]
            with self.assertRaisesRegex(ValueError,"Incomplete river atlas"):
                archive.source_zip("test",True)
            tree["test:resources"].remove("river_fish")
            self.assertNotIn(archive.RIVER+"/provenance.json",archive.source_zip("test",True))

    def test_visitor_source(self):
        folder = ROOT / archive.VISITORS
        meta = json.loads((folder/"provenance.json").read_bytes())
        result = json.loads((folder/meta["response"]).read_bytes())
        self.assertEqual(result["output_sha256"], meta["sha256"])
        self.assertEqual(result["prompt_sha256"], meta["prompt_sha256"])
        self.assertEqual(result["size_actual"], [2048,2048])
        bands = [(r["species"], r["y"]) for r in meta["bands_y_exclusive"]]
        self.assertEqual(bands, [("Wels",[0,1119]), ("Bleak",[1119,1596]), ("Stickle",[1596,2048])])
        if not (folder/meta["source"]).exists():
            return  # Original is excluded from restored release ZIPs.
        self.assertEqual(sha256((folder/meta["source"]).read_bytes()).hexdigest(), meta["sha256"])
        prompt = (folder/meta["prompt"]).read_text(encoding="utf-8").encode()
        self.assertEqual(sha256(prompt).hexdigest(), meta["prompt_sha256"])

    @unittest.skipUnless(EXE, "Supply the built viewer for RCDATA verification")
    def test_readback(self):
        info = json.loads((EXE.parent/"swatches.json").read_bytes())
        release = {"sha256": {"Astrafora.exe": sha256(EXE.read_bytes()).hexdigest()},
                   "swatches": {"mode": info["mode"]}}
        self.assertEqual(restore(EXE, release, CATALOG), info["mode"])
        if "visitor_skins" in info:
            self.assertEqual(restore(EXE, release, CATALOG, require_visitors=True), info["mode"])
        else:
            with self.assertRaisesRegex(ValueError, "missing the visitor atlas"):
                restore(EXE, release, CATALOG, require_visitors=True)
        if "river_scales" in info:
            self.assertEqual(restore(EXE, release, CATALOG, require_river=True), info["mode"])
        else:
            with self.assertRaisesRegex(ValueError, "missing the river atlas"):
                restore(EXE, release, CATALOG, require_river=True)
        with self.assertRaises(ValueError):
            restore(EXE, release, CATALOG+b" ")
        release["swatches"]["mode"] = "wrong"
        with self.assertRaises(ValueError):
            restore(EXE, release, CATALOG)
        release["sha256"]["Astrafora.exe"] = "0"*64
        with self.assertRaisesRegex(ValueError, "Viewer"):
            restore(EXE, release, CATALOG)


if __name__ == "__main__":
    unittest.main()
