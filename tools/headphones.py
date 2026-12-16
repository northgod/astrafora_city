"""Build a local comparison page with synchronized pairs of native 48 kHz takes."""
import argparse
import base64
import json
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


def make_page(folder, output, echoes=False):
    template = Path(__file__).with_name("headphones.html").read_text(encoding="utf-8")
    if template.count(MARKER) != 1:
        raise ValueError("Could not locate audio in template")
    scenes = (("cafe", 12), ("corner", 12), ("arch", 12)) if echoes else (
        ("walk", 24), ("compass", 18), ("street", 12))
    modes = ("direct", "city") if echoes else ("stereo", "hrtf")
    pairs = {
        name: [read_take(folder / f"{name}_{mode}.wav", duration) for mode in modes]
        for name, duration in scenes
    }
    with output.open("x", encoding="utf-8", newline="\n") as stream:
        stream.write(template.replace(MARKER, json.dumps(pairs)))
    print(f"Wrote {output} ({output.stat().st_size:,} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path, help="WAV directory created by --headphones or --echoes")
    parser.add_argument("output", type=Path, help="New .html file, optionally beside walk.mp4")
    parser.add_argument("--echoes", action="store_true", help="Compare direct and propagated audio")
    args = parser.parse_args()
    make_page(args.folder, args.output, args.echoes)
