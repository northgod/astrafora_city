"""Pack the original viewer and static mesh with their matching local Git tag."""
import argparse
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import re
import subprocess
from zipfile import ZipFile, ZIP_DEFLATED, ZipInfo

ROOT = Path(__file__).resolve().parents[1]
DEST = ROOT / "archive"
LIMIT = 3


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT)


def digest(data):
    return sha256(data).hexdigest()


CATALOG = "resources/weaves_v001/provenance.json"
RIVER = "resources/river_fish"
VISITORS = RIVER + "/visitors_v001"


def verify_library(commit):
    """Verify the tagged master pixels before omitting them from a snapshot."""
    expected = {}
    for folder in ("resources/weaves_v001", "resources/kitchen"):
        rows = json.loads(git("show", f"{commit}:{folder}/provenance.json"))
        if not rows:
            raise ValueError("Empty master catalog: " + folder)
        for row in rows:
            name = row["source"]
            if not re.fullmatch(r"originals/[A-Za-z0-9_-]+\.png", name):
                raise ValueError("Unexpected master path: " + name)
            key = f"{commit}:{folder}/{name}"
            if key in expected:
                raise ValueError("Duplicate master: " + key)
            expected[key] = row["sha256"]
    # Stream one Git blob at a time. Never read the working copy in its place.
    with subprocess.Popen(["git", "cat-file", "--batch"], cwd=ROOT,
                          stdin=subprocess.PIPE, stdout=subprocess.PIPE) as proc:
        for key, sha in expected.items():
            proc.stdin.write((key+"\n").encode())
            proc.stdin.flush()
            header = proc.stdout.readline().split()
            if len(header) != 3 or header[1] != b"blob":
                raise ValueError("Missing Git master: " + key)
            data = proc.stdout.read(int(header[2]))
            if proc.stdout.read(1) != b"\n" or digest(data) != sha:
                raise ValueError("Master SHA-256 mismatch: " + key)
        proc.stdin.close()
        if proc.wait():
            raise ValueError("Git library verification failed")
    return len(expected)


def source_zip(commit, embedded):
    # Only opt-in snapshots omit the development library. Plain Git archives,
    # earlier releases and unrelated resources retain their original contents.
    args = ["archive", "--format=zip", commit]
    if embedded:
        def children(tree):
            return git("ls-tree", "--name-only", "-z", tree).decode().split("\0")[:-1]
        roots = [n for n in children(commit) if n != "resources"]
        resources = ["resources/"+n for n in children(commit+":resources") if n not in ("weaves_v001", "kitchen")]
        if RIVER in resources:
            # Omit only the atlas that the current viewer can restore.
            # Validate the tagged originals, never the artist's working tree.
            meta = json.loads(git("show", f"{commit}:{RIVER}/provenance.json"))
            name = meta["source"]
            if (not re.fullmatch(r"originals/river_fish_v[0-9]+\.png", name)
                    or meta["prompt"] != name + ".prompt.txt"):
                raise ValueError("Invalid river atlas paths")
            original = git("show", f"{commit}:{RIVER}/{name}")
            if (len(original) != meta["generation"]["bytes"] or not original.startswith(b"\x89PNG\r\n\x1a\n")
                    or not git("show", f"{commit}:{RIVER}/{name}.prompt.txt").strip()):
                raise ValueError("Incomplete river atlas in Git")
            resources.remove(RIVER)
            river_items = children(commit+":"+RIVER)
            resources.extend(RIVER+"/"+n for n in river_items if n not in ("originals","visitors_v001"))
            if "visitors_v001" in river_items:
                subtree = commit+":"+VISITORS
                skins = json.loads(git("show", subtree+"/provenance.json"))
                for asset in ("visitors.png", "visitors.png.prompt.txt"):
                    data = git("show", subtree+"/"+asset)
                    prompt = asset.endswith(".txt")
                    actual = digest(data.replace(b"\r\n", b"\n") if prompt else data)
                    if not data or actual != skins["prompt_sha256" if prompt else "sha256"]:
                        raise ValueError("Incomplete visitor atlas in Git")
                resources.extend(VISITORS+"/"+n for n in children(subtree)
                                 if n not in ("visitors.png","visitors.png.prompt.txt"))
            resources.extend(RIVER+"/originals/"+n for n in children(commit+":"+RIVER+"/originals")
                             if "originals/"+n not in (name, meta["prompt"]))
        resources.extend("resources/kitchen/"+n for n in children(commit+":resources/kitchen")
                         if n != "originals")
        args.extend(["--", *roots, *resources, CATALOG])
    return git(*args)


def tagged_files(tag):
    commit = git("rev-parse", "--verify", f"refs/tags/{tag}^{{commit}}").strip()
    meta = json.loads(git("show", commit.decode()+":release.json"))
    embedded = meta.get("swatches", {}).get("library") == "git"
    with ZipFile(BytesIO(source_zip(commit.decode(), embedded))) as source:
        files = {n: source.read(n) for n in source.namelist() if not n.endswith("/")}
        stamp = source.getinfo("release.json").date_time
    if any(n.startswith(("tmp/", "archive/", "/")) or ".." in n.split("/") for n in files):
        raise ValueError("Unexpected path in release")
    release = json.loads(files["release.json"])
    if release["version"] != tag:
        raise ValueError("Tag and release.json disagree")
    return commit, files, stamp


def runtime_files(expected):
    files = ["Astrafora.exe", "Astrafora.glb"]
    if "phonon.dll" in expected:
        files += ["phonon.dll", "SteamAudio-LICENSE.txt", "SteamAudio-THIRDPARTY.md"]
    return files


def pack(tag, viewer, mesh, stage=None):
    if not re.fullmatch(r"v\d{3,}", tag, re.ASCII):
        raise ValueError("Expected a release tag such as v012")
    tags = sorted((t for t in git("tag", "--merged", "HEAD").decode().splitlines()
                   if re.fullmatch(r"v\d{3,}", t, re.ASCII)), key=lambda t: int(t[1:]))
    if tag not in tags[-LIMIT:]:
        raise ValueError(f"Select one of {tags[-LIMIT:]}")
    if DEST.resolve() != DEST:
        raise ValueError("Use a local archive/ directory")
    DEST.mkdir(exist_ok=True)
    out = DEST / f"Astrafora_{tag}.zip"
    existing = [p for p in DEST.iterdir() if p.suffix.lower() == ".zip"]
    if out.resolve() != out or out.is_symlink():
        raise ValueError("Cannot write to a linked ZIP")
    if stage is not None:
        # Validate a candidate independently of the three published ZIPs.
        # Staging never changes the contents of archive/.
        if not re.fullmatch(r"archive_r[0-9]{2,3}", stage):
            raise ValueError("Expected a trial directory such as archive_r01")
        folder = ROOT / "tmp" / stage
        if folder.resolve() != folder:
            raise ValueError("Use a local staging directory")
        out = folder / (out.name + ".pending")
        if out.resolve() != out or out.is_symlink():
            raise ValueError("Cannot stage to a linked file")
        folder.mkdir(parents=True, exist_ok=True)
    elif not out.exists() and len(existing) >= LIMIT:
        raise ValueError("Three ZIPs already exist. Review the oldest archive before adding a release.")

    commit, files, stamp = tagged_files(tag)
    release = json.loads(files["release.json"])
    if release.get("swatches", {}).get("library") == "git":
        from swatch_bundle import restore
        total = verify_library(commit.decode())
        print(f"Verified {total} PNG masters in Git")
        restore(viewer, release, files[CATALOG], require_river=RIVER+"/provenance.json" in files,
                require_visitors=VISITORS+"/provenance.json" in files)
    for name in runtime_files(release["sha256"]):
        path = {"Astrafora.exe": viewer, "Astrafora.glb": mesh}.get(name, viewer.parent / name)
        data = path.read_bytes()
        if name in files or digest(data) != release["sha256"][name]:
            raise ValueError(f"{path} does not match the original {tag} release")
        files[name] = data
    license_path = "renderer/Physics/Jolt-LICENSE.txt"
    if license_path in files:
        files["Jolt-LICENSE.txt"] = files[license_path]
    files["REVISION.txt"] = commit + b"\n"
    files["SHA256SUMS.txt"] = "".join(
        f"{digest(files[n])}  {n}\n" for n in sorted(files)
    ).encode()

    buffer = BytesIO()
    with ZipFile(buffer, "w") as archive:
        archive.comment = commit
        for name in sorted(files):
            info = ZipInfo(name, stamp)
            info.create_system = 0
            info.external_attr = 0x20
            archive.writestr(info, files[name], compress_type=ZIP_DEFLATED, compresslevel=4)
    with ZipFile(buffer) as check:
        for name, expected in files.items():
            if check.read(name) != expected:
                raise IOError(name)
    ready = buffer.getvalue()
    if out.exists():
        if out.read_bytes() != ready:
            raise FileExistsError(f"Existing archive differs: {out}")
    else:
        with out.open("xb") as stream:
            stream.write(ready)
        if digest(out.read_bytes()) != digest(ready):
            raise IOError(out)
    print(f"{tag}  {len(files)} files  {len(ready):,} bytes  {digest(ready)}  {out.relative_to(ROOT)}")
    return out, digest(ready), tags


def check_archive(path, tag):
    """Only the unmodified distribution that belongs to this tag may rotate."""
    if path.resolve() != path or path.is_symlink() or not path.is_file() or path.stat().st_nlink != 1:
        raise ValueError(f"Expected a regular unlinked ZIP: {path}")
    rev, source, _ = tagged_files(tag)
    expected = json.loads(source["release.json"])["sha256"]
    values = {n: digest(data) for n, data in source.items()}
    for name in runtime_files(expected):
        values[name] = expected[name]
    license_path = "renderer/Physics/Jolt-LICENSE.txt"
    if license_path in values:
        values["Jolt-LICENSE.txt"] = values[license_path]
    values["REVISION.txt"] = digest(rev + b"\n")
    values["SHA256SUMS.txt"] = digest("".join(f"{values[n]}  {n}\n" for n in sorted(values)).encode())
    with ZipFile(path) as archive:
        if archive.comment != rev or sorted(archive.namelist()) != sorted(values):
            raise ValueError(f"Unexpected ZIP contents: {path}")
        for name, value in values.items():
            if digest(archive.read(name)) != value:
                raise ValueError(f"Modified file {name} in {path}")
    return digest(path.read_bytes())


def rotate(tag, candidate, fingerprint, tags):
    """Publish a verified local restore copy after pushing the release."""
    head = git("rev-parse", "HEAD").strip()
    if (tags[-1] != tag or head != git("rev-parse", f"refs/tags/{tag}^{{commit}}").strip()
            or head != git("rev-parse", "refs/remotes/origin/main").strip()):
        raise ValueError("Publish the latest release to origin/main and verify its GitHub tag first")
    if len({int(t[1:]) for t in tags}) != len(tags):
        raise ValueError("Ambiguous version numbers")
    if DEST.resolve() != DEST or DEST.is_symlink():
        raise ValueError("Use a local archive/ directory")
    def inventory():
        return {p for p in DEST.iterdir() if p.suffix.lower() == ".zip"}
    existing = inventory()
    previous = tags[:-1][-min(len(existing), LIMIT):] if existing else []
    expected = {DEST / f"Astrafora_{t}.zip": t for t in previous}
    if expected.keys() != existing:
        raise ValueError("Expected only the preceding releases in archive/")
    original = {path: check_archive(path, t) for path, t in expected.items()}
    target = DEST / f"Astrafora_{tag}.zip"
    if check_archive(candidate, tag) != fingerprint:
        raise ValueError("Staged ZIP changed")
    if (inventory() != existing or target.exists() or target.is_symlink()
            or any(digest(path.read_bytes()) != value for path, value in original.items())):
        raise ValueError("Archive changed during verification")
    if len(existing) == LIMIT:
        oldest = next(iter(expected))  # ordered by numeric Git tag
        # Give the one retiring ZIP its new name before the same-volume
        # replacement. If the staged file cannot be installed, restore it.
        oldest.rename(target)
        try:
            if digest(target.read_bytes()) != original[oldest]:
                raise ValueError("Retiring ZIP changed")
            candidate.replace(target)
        except BaseException:
            if not oldest.exists() and target.exists() and digest(target.read_bytes()) == original[oldest]:
                target.rename(oldest)
            raise
        print(f"Replaced {oldest.name} with {target.name}")
        original.pop(oldest)
    else:
        candidate.rename(target)
    original[target] = fingerprint
    if inventory() != original.keys() or any(digest(p.read_bytes()) != h for p, h in original.items()):
        raise IOError("Archive verification failed after publication")
    print("Verified:", ", ".join(p.name for p in original))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tag")
    parser.add_argument("viewer", type=Path)
    parser.add_argument("mesh", type=Path)
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--stage", metavar="archive_rNN", help="Verify a candidate in tmp/ without replacing a ZIP")
    action.add_argument("--rotate", metavar="archive_rNN",
                        help="Stage and publish the latest verified release, replacing only the oldest of three")
    args = parser.parse_args()
    prepared = pack(args.tag, args.viewer, args.mesh, args.stage or args.rotate)
    if args.rotate:
        rotate(args.tag, *prepared)
