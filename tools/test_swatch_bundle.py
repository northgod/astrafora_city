"""Run with python -B tools/test_swatch_bundle.py [path to a built Astrafora.exe]."""
from hashlib import sha256
from pathlib import Path
import json
import sys
import unittest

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

    @unittest.skipUnless(EXE, "Supply the built viewer for RCDATA verification")
    def test_readback(self):
        info = json.loads((EXE.parent/"swatches.json").read_bytes())
        release = {"sha256": {"Astrafora.exe": sha256(EXE.read_bytes()).hexdigest()},
                   "swatches": {"mode": info["mode"]}}
        self.assertEqual(restore(EXE, release, CATALOG), info["mode"])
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
