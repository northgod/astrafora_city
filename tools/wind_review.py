"""Compose the six matched Scarlet Renderer takes for offline review (Windows)."""
import argparse
import os
from pathlib import Path
import shutil
import struct
import subprocess


TITLES = ("ヤナギと石畳", "幹と枝分かれ", "風を受ける梢", "花屋の鉢", "白い花", "木漏れ日")
FRAMES = 144
WIDTH = 768


def label(font, text, x, y, size, color):
    return (f"drawtext=fontfile='{font}':text='{text}':x={x}:y={y}:"
            f"fontsize={size}:fontcolor=0x{color}")


def compose(source: Path, dst: Path):
    """Use a single stream so both sides stay locked when scrubbing or looping."""
    fonts = Path(os.environ.get("WINDIR", "C:/Windows")) / "Fonts"
    title, sans = fonts / "yumindb.ttf", fonts / "YuGothM.ttc"
    if not all(f.is_file() for f in (title, sans)):
        raise SystemExit("Install Yu Mincho and Yu Gothic for the shot labels.")
    title, sans = (f.as_posix().replace(":", r"\:") for f in (title, sans))
    inputs, filters = [], []
    for i, name in enumerate(TITLES):
        for mode in ("rigid", "flex"):
            base = source / f"{i}_{mode}_%d.png"
            for j in range(FRAMES):
                frame = source / f"{i}_{mode}_{j}.png"
                with frame.open("rb") as stream:
                    header = stream.read(24)
                if header[:8] != b"\x89PNG\r\n\x1a\n" or struct.unpack(">II", header[16:]) != (WIDTH, 432):
                    raise ValueError(f"Unexpected frame: {frame}")
            if (source / f"{i}_{mode}_{FRAMES}.png").exists():
                raise ValueError("Expected one six-second cycle.")
            inputs.extend(["-threads", "2", "-framerate", "24", "-start_number", "0", "-i", str(base)])
        parts = [f"[{2*i}:v][{2*i+1}:v]hstack=inputs=2",
                 "pad=1536:544:0:64:color=0x10211f",
                 "drawbox=x=767:y=0:w=2:h=544:color=0x10211f:t=fill"]
        for x, caption, tone in ((0, "従来の揺れ", "ceccc3"), (768, "枝と茎のしなり", "f2cf90")):
            parts += [label(title, f"0{i+1}　{name}", x+24, 18, 27, "fff2d8"),
                      label(sans, caption, x+560, 22, 21, tone),
                      label(sans, "ASTRAFORA     /     WIND STUDIES     •     017", x+24, 512, 14, "bdcac1"),
                      label(sans, "同時刻　　24 fps", x+596, 511, 15, "bdcac1")]
        filters.append(",".join(parts) + f"[pair{i}]")
    filters.append("".join(f"[pair{i}]" for i in range(6)) + "concat=n=6:v=1:a=0[out]")
    dst.mkdir()
    subprocess.run(["ffmpeg", "-nostdin", "-loglevel", "error", "-n", "-filter_complex_threads", "4",
                    *inputs, "-filter_complex", ";".join(filters), "-map", "[out]", "-an",
                    "-c:v", "libx264", "-threads", "5", "-pix_fmt", "yuv420p", "-crf", "16",
                    "-g", "24", "-movflags", "+faststart", str(dst / "wind.mp4")], check=True)
    shutil.copyfile(Path(__file__).with_name("wind.html"), dst / "index.html")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="output from --sway 144 768 8")
    parser.add_argument("destination", type=Path, help="a new review folder")
    args = parser.parse_args()
    compose(args.source, args.destination)
