"""Build a local comparison page with synchronized pairs of native 48 kHz takes."""
import argparse
import base64
import json
import math
from pathlib import Path
import struct

MARKER = "/*WAV_PAIRS*/null"


def read_take(path, seconds):
    # The native --headphones exporter writes a fixed 44-byte PCM header.
    size = 48000 * seconds * 4
    header = struct.pack("<4sI8sIHHIIHH4sI", b"RIFF", size + 36, b"WAVEfmt ", 16,
                         1, 2, 48000, 192000, 4, 16, b"data", size)
    wav = path.read_bytes()
    if len(wav) != size + 44 or not wav.startswith(header):
        raise ValueError(f"Expected {seconds} s native stereo PCM in {path}")
    return base64.b64encode(wav).decode("ascii")


def make_page(folder, output, echoes=False, visit=False):
    template = Path(__file__).with_name("headphones.html").read_text(encoding="utf-8")
    if template.count(MARKER) != 1:
        raise ValueError("Could not locate audio in template")
    scenes = (("visit", 18),) if visit else (("cafe", 12), ("corner", 12), ("arch", 12)) if echoes else (
        ("walk", 24), ("compass", 18), ("street", 12))
    modes = ("direct", "city") if echoes or visit else ("stereo", "hrtf")
    pairs = {
        name: [read_take(folder / f"{name}_{mode}.wav", duration) for mode in modes]
        for name, duration in scenes
    }
    if visit:
        path = json.loads((folder / "tour.json").read_text(encoding="utf-8"))
        rows = path["frames"]
        if (not 1 < path["width"] < 100 or len(rows) != 18 * 24
                or any(not isinstance(row, list) or len(row) != 5
                       or not all(isinstance(x, (float, int)) and math.isfinite(x) for x in row)
                       or not 0 <= row[4] <= 1 for row in rows)):
            raise ValueError("Expected 432 camera frames with finite pose and hinge values")
        pairs["plan"] = {"width": float(path["width"]), "frames": rows}
    with output.open("x", encoding="utf-8", newline="\n") as stream:
        stream.write(template.replace(MARKER, json.dumps(pairs)))
    print(f"Wrote {output} ({output.stat().st_size:,} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path, help="WAV directory created by --headphones, --echoes or --visitwav")
    parser.add_argument("output", type=Path, help="New .html file, optionally beside walk.mp4")
    study = parser.add_mutually_exclusive_group()
    study.add_argument("--visit", action="store_true", help="White Cat Cafe, tracked camera and door")
    study.add_argument("--echoes", action="store_true", help="Compare direct and propagated audio")
    args = parser.parse_args()
    make_page(args.folder, args.output, args.echoes, args.visit)
