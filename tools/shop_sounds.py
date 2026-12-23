"""Embed audition clips as mono PCM. Native builds only need Python's stdlib."""
from pathlib import Path
import hashlib
import json
import struct
import sys
import wave

SOURCE = Path(__file__).resolve().parents[1] / "resources/sound/shopfront_v002/edits"


def samples(path, entry):
    if hashlib.sha256(path.read_bytes()).hexdigest() != entry["sha256"]:
        raise ValueError(f"Shop sound hash mismatch: {path.name}")
    with wave.open(str(path), "rb") as src:
        n = src.getnframes()
        if ((src.getframerate(), src.getnchannels(), src.getsampwidth()) != (48000, 2, 3)
                or n != entry["samples"] or not 0 < n <= 48000 * 4):
            raise ValueError(f"Invalid shop sound format: {path.name}")
        raw = src.readframes(n)
    if len(raw) != 6 * n:
        raise ValueError(f"Short shop sound: {path.name}")
    for l, r in struct.iter_unpack("<3s3s", raw):
        total = int.from_bytes(l, "little", signed=True) + int.from_bytes(r, "little", signed=True)
        yield total >> 9


def main(out):
    entries = {e["file"]: e for e in json.loads((SOURCE / "index.json").read_text("utf-8"))["clips"]}
    lines = ["#pragma once", "namespace shop_pcm {"]
    for name in ("doorbell", "oak", "iron"):
        path = SOURCE / (name + ".wav")
        data = list(samples(path, entries[path.name]))
        lines.append("inline constexpr short " + name + "[]={")
        for i in range(0, len(data), 16):
            lines.append(",".join(map(str, data[i:i + 16])) + ",")
        lines.append("};")
    lines.append("} // namespace shop_pcm")
    out.write_text("\n".join(lines) + "\n", encoding="ascii")
    # Keep only the 24-bit library masters in source control.
    terrace = SOURCE.parents[1] / "terrace_v001/edits"
    records = json.loads((terrace / "index.json").read_text("utf-8"))["clips"]
    for name in ("watcher", "hour"):
        entry = next(e for e in records if e["file"] == name + ".wav")
        raw = samples(terrace / entry["file"], entry)
        with (out.parent / (name + ".pcm")).open("xb") as file:
            file.write(struct.pack("<%dh" % entry["samples"], *raw))


if __name__ == "__main__":
    main(Path(sys.argv[1]))
