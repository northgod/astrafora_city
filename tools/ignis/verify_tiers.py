"""Verify the 18 residence texture comparisons produced by --tiercheck."""
from argparse import ArgumentParser
from pathlib import Path
from PIL import Image, ImageChops


def verify(folder):
    canvas = None
    for index in range(18):
        pair = [folder / f"{version}_{index}.png" for version in ("auto", "full")]
        with Image.open(pair[0]) as stream, Image.open(pair[1]) as pinned:
            if canvas is None:
                canvas = stream.size
            if stream.size != canvas or pinned.size != canvas or stream.mode != pinned.mode:
                raise ValueError(f"Format mismatch at capture {index}")
            # Inspect all channels, including RGB pixels under an unchanged alpha.
            diff = ImageChops.difference(stream, pinned)
            if any(channel.getbbox() for channel in diff.split()):
                raise ValueError(f"Pixel mismatch at capture {index}: {diff.getextrema()}")
    print(f"PASS 18/18 pairs, {canvas[0]} x {canvas[1]}, all channels equal")


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    verify(parser.parse_args().folder)
