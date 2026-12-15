"""Emit city-side standing marks for the provisional scarlet-avatar/1 layout."""
import argparse
import csv
import hashlib
import json
import math
from pathlib import Path

ASSETS = Path(__file__).resolve().parents[1] / "resources"
SHOPS = ("bakery", "milk_cafe", "smith", "guild", "kitchen",
         "bindery", "remedies", "flowers", "orrery")


def validate_kit(folder, name):
    # Read just the index and the character list. Assets stay with their author.
    manifest = json.loads((folder / "manifest.json").read_bytes())
    if manifest.get("schema") != "scarlet-avatar/1" or manifest.get("kind") not in ("kit", "crowd"):
        raise ValueError("Expected a scarlet-avatar/1 kit or crowd index")
    data = (folder / "characters.json").read_bytes()
    if hashlib.sha256(data).hexdigest() != manifest["outputs"]["characters.json"]:
        raise ValueError("Character index changed")
    matches = [r for r in json.loads(data) if r["id"] == name]
    if len(matches) != 1 or matches[0].get("schema") != manifest["schema"]:
        raise ValueError("Unknown, duplicate or incompatible character")


def placement(row, name):
    p = tuple(float(row[f"ground_{axis}_m"]) for axis in "xyz")
    door = tuple(float(row[f"door_{axis}_m"]) for axis in "xyz")
    face = tuple(float(row[f"face_{axis}"]) for axis in "xyz")
    if not all(abs(v) < 50000 for v in p + door + face):
        raise ValueError("Invalid position")
    dx, dz = door[0] - p[0], door[2] - p[2]
    d = math.hypot(dx, dz)
    if d < 0.1 or math.dist(face, (dx / d, 0, dz / d)) > 0.0001:
        raise ValueError("Inconsistent facing at " + row["shop"])
    # Plain city coordinates. GLB exporters perform the Z reflection once.
    yaw = round(math.degrees(math.atan2(face[0], face[2])), 6)
    return dict(character=name, x=p[0], y=p[1], z=p[2], yaw=yaw)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--shop", choices=(*SHOPS, "all"), default="bakery")
    parser.add_argument("--character", default="Resident")
    parser.add_argument("--avatars", type=Path, help="check a local avatar kit or crowd index")
    args = parser.parse_args()
    if not args.character.strip():
        parser.error("Expected an avatar ID")
    if args.avatars:
        validate_kit(args.avatars, args.character)
    with (ASSETS / "Doorways.csv").open(encoding="utf-8-sig", newline="") as f:
        rows = list(csv.DictReader(f))
    if tuple(r["shop"] for r in rows) != SHOPS:
        raise ValueError("Unexpected door list")
    print(json.dumps([placement(r, args.character) for r in rows
                      if args.shop in (r["shop"], "all")], separators=(",", ":"), allow_nan=False))


if __name__ == "__main__":
    main()
