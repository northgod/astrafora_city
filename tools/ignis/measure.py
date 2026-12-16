"""Build the Ignis feasibility sheets from the v037 survey. Run from the city root.

python -X utf8 -B tools/ignis/measure.py tmp/build_r117 tmp/ignis_study_r01 --render
Dependencies: numpy, shapely. --render also needs the v037 renderer and GPU.
The HTML is standalone. The survey checks building footprints, not roof overhangs.
"""

import argparse
import base64
import csv
import hashlib
import json
import struct
import subprocess
from pathlib import Path

import numpy as np
from shapely.geometry import Polygon, box
from shapely.ops import unary_union

ROOT = Path(__file__).resolve().parents[2]
ap = argparse.ArgumentParser(description=__doc__)
ap.add_argument("build", type=Path)
ap.add_argument("output", type=Path)
ap.add_argument("--render", action="store_true")
args = ap.parse_args()
target = args.output.resolve()
if not target.is_relative_to((ROOT / "tmp").resolve()) or target.exists():
    ap.error("Choose a fresh study directory under tmp/")
glb = (args.build / "Astrafora.glb").resolve()
exe = glb.with_name("Astrafora.exe")
plan = ROOT / "resources" / "coordinates.json"
for path, sha in [
    (glb, "7c0670886e9a9b1fa69ce3fb0b98b12685199932bc265435b352975ad9984df2"),
    (plan, "7ee508a7a3bc99d8dcecf760dd81f134185a20f21b6465bbc2f6b190b30fbe34"),
] + (
    [(exe, "0ba24e335d513ec8a2bfafce53454a63210e6086af3988db55e4c893ebbf66c1")]
    if args.render
    else []
):
    if hashlib.sha256(path.read_bytes()).hexdigest() != sha:
        raise ValueError("Survey is specific to v037: " + str(path))

# u is across the frontage towards the school. v is uphill from the approach.
# Apply the bridge-frame rotation in survey.py, then undo the GLB z reflection.
meta = json.loads(plan.read_text(encoding="utf-8-sig"))


def point(name):
    return np.array(meta["points"][name][1:3])


B, C = map(point, meta["bridges"]["foot"]["ends"])
bridge_origin = (B + C) / 2
cs, sn = (C - B)[::-1] / np.linalg.norm(C - B)
R = np.array([[cs, sn], [-sn, cs]])
F = point("stairTop") - point("ignis")
F = F / np.linalg.norm(F)
T = np.array([-F[1], F[0]])
G = (point("ignis") - bridge_origin) @ R
U = np.stack([T, -F]) @ R


def tosite(xz):
    return (xz - G) @ U.T


with glb.open("rb") as file:
    file.seek(12)
    n, t = struct.unpack("<II", file.read(8))
    data = json.loads(file.read(n))
    ofs = file.tell() + 8


def unpack(i):
    a = data["accessors"][i]
    v = data["bufferViews"][a["bufferView"]]
    dim = {"SCALAR": 1, "VEC3": 3}[a["type"]]
    dtype = {5126: "f4", 5125: "u4"}[a["componentType"]]
    start = ofs + v.get("byteOffset", 0) + a.get("byteOffset", 0)
    return np.memmap(glb, dtype, "r", start, (a["count"], dim))


xyz = unpack(0)
ids = unpack(2).reshape(-1, 3)
keep = (abs(xyz[:, 0] - G[0]) < 181) & (abs(-xyz[:, 2] - G[1]) < 181)
ix = ids[keep[ids].all(axis=1)]
sites = np.empty(xyz.shape, np.float64)
sites[keep, :2] = tosite(xyz[keep, ::2] * [1, -1])
sites[keep, 2] = xyz[keep, 1]
tri = sites[ix]


# First annular ground mesh of the pinned export. Interpolate on actual triangles.
def floor(x, y):
    t = tri[ix[:, 0] < 1150000]
    a = t[:, 0]
    b, c = t[:, 1] - a, t[:, 2] - a

    def cross(u, v):
        return u[:, 0] * v[:, 1] - u[:, 1] * v[:, 0]

    d = cross(b, c)
    d[abs(d) < 1e-8] = np.nan
    f = [x, y] - a[:, :2]
    s, u = cross(f, c) / d, cross(b, f) / d
    k = np.flatnonzero((s >= -1.0e-5) & (u >= -1.0e-5) & (s + u <= 1.00001))[0]
    return round(float(a[k, 2] + s[k] * b[k, 2] + u[k] * c[k, 2]), 2)


# outer.hpp::farHome uses two opposed triangular gables. The street houses
# have their own address book. Never double count them at the street mouth.
gab = []
for j in np.where(
    (np.ptp(tri[:, :, 2], axis=1) > 3.75) & (np.ptp(tri[:, :, 2], axis=1) < 10.4)
)[0]:
    q = tri[j][np.argsort(tri[j, :, 2])]
    a, b, c = q
    if (
        abs(a[2] - b[2]) < 0.002
        and np.linalg.norm((a[:2] + b[:2]) / 2 - c[:2]) < 0.002
        and 9.98 < np.linalg.norm(b - a) < 15.82
    ):
        gab.append([a, b, c])
homes = []
for i, (a, b, c) in enumerate(gab):
    for u, v, w in gab[i + 1 : i + 4]:
        delta = np.sort([a - c, b - c], axis=0) - np.sort([u - w, v - w], axis=0)
        if (
            np.linalg.norm(delta) < 0.002
            and abs(c[2] - w[2]) < 0.002
            and 11.98 < np.linalg.norm(c - w) < 19.12
        ):
            pts = np.array([a, b, b + w - c, a + w - c])[:, :2]
            x, y = pts.mean(axis=0)
            if abs(x) < 82 and -70 < y < 115 and (y > -39 or abs(x) > 27):
                homes.append((pts, "outer"))
            break

with (ROOT / "resources" / "Housebook.csv").open(encoding="utf-8-sig") as f:
    for row in csv.DictReader(f):
        c = tosite(np.array([float(row["x"]), float(row["z"])]))
        if abs(c[0]) < 82 and -70 < c[1] < 115:
            normal = np.array([float(row["front_x"]), float(row["front_z"])]) @ U.T
            s = np.array([-normal[1], normal[0]]) * float(row["width"]) / 2
            d = normal * float(row["depth"])
            homes.append((np.array([c - s, c + s, c + s - d, c - s - d]), "street"))

# Proposal in metres. Keep the forecourt marker and existing route intact.

blocks = [
    (-23, 12, 23, 24, "lodge"),
    (22, -22, 40, 12, "dining"),
    (22, -34, 39, -22, "kitchen"),
    (40, -4, 43, 5, "balcony"),
    (-40, -20, -22, 12, "training"),
    (-40, -29, -22, -20, "changing"),
]
wings = [(-57, -16), (-26, 24), (0, 25), (30, 24), (55, -10.4)]
for i, (u, v) in enumerate(wings):
    blocks.append((u - 7, v, u + 7, v + 64, "ABCDE"[i]))
bridges = [
    (-50, 12, -23, 20, "west"),
    (23, 12, 48, 21, "east"),
    (-28, 20, -24, 24, "B2"),
    (-2, 24, 2, 25, "C2"),
    (28, 21, 32, 24, "D2"),
]

union = unary_union([box(*b[:4]) for b in blocks + bridges])
survey = []
for pts, kind in homes:
    poly = Polygon(pts)
    overlaps = [b[-1] for b in blocks + bridges if box(*b[:4]).intersects(poly)]
    survey.append(
        [pts.round(3).tolist(), kind, overlaps, round(union.distance(poly), 3)]
    )
affected = [o for o in survey if o[2]]
close = [o for o in survey if not o[2] and o[3] < 3]
assert len(affected) == 9 and not any(o[1] == "street" for o in affected)
assert len(close) == 6 and abs(union.area - 7086) < 0.01
assert all(floor(0, v) > 18 for v in [0, 12])
print("affected", len(affected), "within 3m", len(close), "footprint", union.area)
study = dict(
    houses=survey,
    blocks=blocks + bridges,
    wings=wings,
    ground=[[floor(u, v) for u in range(-72, 73, 8)] for v in range(-40, 105, 8)],
    clips={},
)
target.mkdir(parents=True)


# v037 weather replay, with an unmodified viewer and no window-frame overlay.
def measure_window(label, v=43, eye=26.0, hour=7.35, fov=32):
    origin = np.r_[G + np.array([61.8, v]) @ U, eye][[0, 2, 1]]
    look = origin + np.r_[(U[0] - 0.105 * U[1]) * 180, 0.095 * 180][[0, 2, 1]]
    prefix = "ASTRAFORA_RAIN_033 0 ASTRAFORA_RAIN_030 1450 56 0 11.625 0.36 "
    numbers = " ".join(f"{i:.7f}" for i in [*origin, *look, fov])
    line = prefix + numbers + f" 1 1 1 1 3 2 183.625 {hour} 1 0 1\n"
    take = target / (label + ".rain")
    take.write_text(line, encoding="ascii")
    if args.render:
        dest = target / (label + ".png")
        subprocess.run(
            [str(exe), "--rainshot", str(take), "1280", "32", str(dest)],
            check=True,
            stdout=subprocess.DEVNULL,
            cwd=ROOT,
        )
        study["clips"][label] = (
            "data:image/png;base64," + base64.b64encode(dest.read_bytes()).decode()
        )
    print("window", label, origin.round(3))


measure_window("window")
measure_window("onebay", v=39.4)
measure_window("floor3", eye=22.4)
measure_window("night", hour=22.9)
measure_window("field", fov=18)
template = Path(__file__).with_name("sheets.html").read_text(encoding="utf8")
(target / "Ignis.html").write_text(
    template.replace("/*SURVEY*/null", json.dumps(study, separators=(",", ":"))),
    encoding="utf8",
)
