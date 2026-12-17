"""Verify the first volume without accessing the production tmp/ or the network."""
import argparse
import hashlib
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2] / "guide"


def require(ok, what):
    if not ok:
        raise ValueError(what)


def check(path, wanted, size=None):
    require(path.is_file(), f"missing file: {path}")
    if size is not None:
        require(path.stat().st_size == size, f"size changed: {path}")
    with path.open("rb") as f:
        h = hashlib.sha256()
        for chunk in iter(lambda: f.read(2 ** 20), b""):
            h.update(chunk)
    require(h.hexdigest() == wanted, f"SHA-256 mismatch: {path}")


def verify(root, originals):
    def read(name):
        return json.loads((root / "records/v001" / (name + ".json")).read_text("utf-8"))

    site = root / "site"
    media = site / "v001"
    records = read("masters") + read("sources")
    plates, films, books = read("plates"), read("films"), read("books")
    require((len(plates), len(films), len(books)) == (303, 52, 6), "incomplete volume")
    require(len(records) == len({r[0] for r in records}) == 2853, "incomplete originals")
    hashes = {h for _, _, h in records}
    expected = []
    for key, _, caption, topic, version, original, digest, n in plates:
        require(original in hashes, f"missing source record: {key}")
        check(media / f"plates/{key}.webp", digest, n)
        expected.append([key, caption, topic, version])
    for num, _, v, title, duration, audio, original, digest, n in films:
        key = f"f{num:02d}"
        require(original in hashes, f"missing source record: {key}")
        check(media / f"films/{key}.mp4", digest, n)
        expected.append([key, title, "映像", "v0" + v, duration, bool(audio)])
    for _, name, digest, n in books:
        check(root / "library/v001" / name, digest, n)
    thumbs = read("previews")
    require(len(thumbs) == len(expected), "preview count changed")
    for name, digest in thumbs.items():
        check(media / name, digest)
    js = (site / "catalogue.js").read_text("utf-8")
    catalogue = json.loads(js.split("const catalogue = ", 1)[1].split(";", 1)[0])
    keys = {row[0] for row in expected}
    require(len(keys) == len(expected), "duplicate plate or film ID")
    for i, row in enumerate(expected):
        if len(row) > 4:
            row[4] = round(row[4], 2)
            require(row[4] == round(catalogue[i][4], 2), row[0])
            row[4] = catalogue[i][4]
        require(catalogue[i] == row, f"catalogue mismatch: {row[0]}")
    for key in keys:
        subdir = "films" if re.fullmatch(r"f[0-9]{2}", key) else "small"
        require(f"{subdir}/{key}.webp" in thumbs, key)
    text = (site / "index.html").read_text("utf-8")
    for attr in re.findall(r'data-(?:row|pic|open)="([^"]+)"', text):
        require(set(attr.split()) <= keys, attr)
    require('tmp/' not in text, "temporary link in guide")
    print("355 media files, 355 previews, 6 books and catalogue verified")
    if originals:
        folder = root / "masters/v001"
        for name, size, digest in records:
            check(folder / name, digest, size)
        links = re.findall(r'<a href="([^"]+\.html)">', (folder / "index.html").read_text("utf-8"))
        require(len(links) == 26 and all((folder / name).is_file() for name in links),
                "incomplete original gallery")
        print("2,853 originals and 26 gallery links verified")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--masters", action="store_true", help="include local originals")
    verify(ROOT, parser.parse_args().masters)
