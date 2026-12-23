"""Astrafora guide, build and preview classifier for tmp-janitor-classifier/1. Reads files only.

Guide candidates need identical archived copies. The named build unit
has its own narrow list of generated artifacts. The caller controls scope, completion, plan approval and verification.
Run from the story repository with Python -B, for example:
    python -B tools/tmp-janitor/janitor.py audit <city-folder> --json
"""
from __future__ import annotations

import hashlib
import json
import os
from pathlib import Path, PurePosixPath, PureWindowsPath
import re
import stat
import sys
from urllib.parse import unquote

INTERFACE = "tmp-janitor-classifier/1"
ROOT = Path(__file__).absolute().parents[1]
# Only types used by the guide. For ancillary files require the same leaf
# name too (a common snippet of JSON/HTML is a poor indicator of provenance).
MEDIA = {".png", ".jpg", ".jpeg", ".webp", ".gif", ".mp4", ".webm", ".mov",
         ".wav", ".mp3", ".m4a", ".flac"}
ANCILLARY = {".pdf", ".rain", ".csv", ".txt", ".html", ".json", ".js", ".css", ".glb"}
DOCUMENTS = {".md", ".txt", ".rst", ".yaml", ".yml", ".json", ".toml", ".html",
             ".js", ".ps1", ".bat", ".sh", ".py", ".cpp", ".hpp", ".cuh"}
RESERVED = re.compile(r"^(?:build|archive|jolt|phonon|profile|cache|browser|node_modules|"
                      r"__pycache__|_janitor|\.git)(?:[_. -]|$)", re.I)
REF = re.compile(r"""(?i)(?<![\w.-])tmp/+([^\s"'<>|\x60?#]+)""")
QUOTED = re.compile(r"""(?i)(?:[\x60"']|<)(?:\.\.?/)*tmp/([^\x60"'<>\r\n|?#]+)""")
MARKDOWN = re.compile(r"(?i)\]\((?:\.\.?/)*tmp/([^\r\n)?#]+)")
HOLD_REF = "資料に参照先の記載あり"
HOLD_MISC = "観光ガイドの収蔵対象外"
HOLD_MISSING = "台帳と保管先の両方で一致する写しなし"
HOLD_UNSAFE = "リンク・保護属性・読取不能または変更あり"


def safe_name(name):
    """The same relative name must be safe on Windows and on POSIX."""
    return (isinstance(name, str) and name and not name.startswith("/")
            and not any(c in name for c in ("\\", ":", "\x00"))
            and all(s and s not in (".", "..") and not s.endswith((" ", ".")) and
                    not PureWindowsPath(s).is_reserved() for s in name.split("/")))


def is_link(st):
    return stat.S_ISLNK(st.st_mode) or bool(getattr(st, "st_file_attributes", 0)
                                           & stat.FILE_ATTRIBUTE_REPARSE_POINT)


def regular(root, rel):
    p = root
    for part in rel.split("/"):
        p /= part
        info = p.lstat()
        if is_link(info):
            raise ValueError("link or reparse point")
    if not stat.S_ISREG(info.st_mode) or info.st_nlink != 1:
        raise ValueError("not an independent file")
    return info


def fingerprint(root, rel, size, *, source=False):
    """Do not use a stale size, a hard link or a file changing under us."""
    try:
        before = regular(root, rel)
        if before.st_size != size:
            return None
        if source and getattr(before, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_READONLY:
            return None
        digest = hashlib.sha256()
        with (root / rel).open("rb") as f:
            for block in iter(lambda: f.read(1024 * 1024), b""):
                digest.update(block)
        after = regular(root, rel)
        if (before.st_size, before.st_mtime_ns) == (after.st_size, after.st_mtime_ns):
            return digest.hexdigest()
    except (OSError, ValueError):
        pass
    return None


def ledger(root):
    """Yield project-relative destinations from the two guide record formats."""
    records = root / "guide/records"
    for folder in (root / "guide", records):
        if is_link(folder.lstat()):
            raise ValueError("linked guide folder")

    def read(key):
        regular(records, key)
        return json.loads((records / key).read_bytes())

    for book in ("masters", "sources"):
        for name, size, digest in read("v001/" + book + ".json"):
            yield "guide/masters/v001/" + name, size, digest
    for _, name, digest, size in read("v001/books.json"):
        yield "guide/library/v001/" + name, size, digest
    for num, *_, digest, size in read("v001/films.json"):
        yield f"guide/site/v001/films/f{num:02d}.mp4", size, digest
    for key, *_, digest, size in read("v001/plates.json"):
        yield f"guide/site/v001/plates/{key}.webp", size, digest
    for name, digest in read("v001/previews.json").items():
        # Preview records contain a digest only. Obtain length from the copy.
        yield "guide/site/v001/" + name, None, digest

    for issue in sorted(records.iterdir()):
        if not re.fullmatch(r"[a-zA-Z0-9_-]+_v[0-9]+", issue.name):
            continue
        if is_link(issue.lstat()):
            raise ValueError("linked issue")
        data = read(issue.name + "/files.json")
        if data["city"] != issue.name.rsplit("_", 1)[-1]:
            raise ValueError("wrong guide issue")
        for key, area in (("originals", "masters"), ("reader", "library")):
            for name, size, digest in data[key]:
                if not name.startswith(f"{area}/{issue.name}/"):
                    raise ValueError("record outside its issue")
                yield "guide/" + name, size, digest


def catalogue(root):
    index = {}
    seen = set()
    for path, size, digest in ledger(root):
        if (not safe_name(path) or path.casefold() in seen or
                not re.fullmatch("[0-9a-f]{64}", digest)):
            raise ValueError(f"invalid or repeated guide record: {path}")
        seen.add(path.casefold())
        if size is None:
            try:
                size = regular(root, path).st_size
            except (ValueError, OSError):
                continue
        if type(size) is not int or size <= 0:
            raise ValueError(f"invalid byte count: {path}")
        key = (size, PurePosixPath(path).suffix.lower())
        index.setdefault(key, {}).setdefault(digest, []).append(path)
    return index


def mentions(text):
    """Conservatively pin explicit tmp names, including command examples."""
    # Tokenize before decoding %20. A second link on the same line must
    # not turn a referenced folder name into a different, unprotected path.
    text = text.replace("\\", "/")
    for regex in (REF, QUOTED, MARKDOWN):
        for value in regex.findall(text):
            value = unquote(value).replace("\\", "/").rstrip(".,:;。，、）」)]}*/ ").casefold()
            if value and ".." not in value.split("/"):
                yield value


def references(root):
    pins = set()

    def fail(exc):
        raise exc

    for directory, dirs, names in os.walk(root, onerror=fail, followlinks=False):
        base = Path(directory)
        dirs[:] = [d for d in dirs if d not in ("tmp", ".git", "archive", "__pycache__")
                   and not is_link((base / d).lstat())]
        for name in names:
            path = base / name
            if path.suffix.lower() not in DOCUMENTS or is_link(path.lstat()):
                continue
            if base == root / "tools" and name in ("janitor_classifier.py", "test_janitor_classifier.py"):
                continue
            pins.update(mentions(path.read_text(encoding="utf-8-sig")))
    return pins


def classify(item, tmp, index, pins, verified):
    name, size = item["path"], item["bytes"]
    def hold(reason):
        return {"path": name, "action": "hold", "reason": reason}

    if item["record_ref"]:
        return hold("制作記録の参照あり")
    if item["symlink"] or not safe_name(name):
        return hold(HOLD_UNSAFE)
    path = PurePosixPath(name)
    suffix = path.suffix.lower()
    if (suffix not in MEDIA | ANCILLARY or any(RESERVED.match(p) for p in path.parts)
            or re.fullmatch(r"\d+", path.stem)):
        return hold(HOLD_MISC)
    # A folder mentioned by a recipe may be used in its entirety (e.g. %d.png).
    if name.casefold() in pins or any(p.as_posix().casefold() in pins for p in path.parents):
        return hold(HOLD_REF)
    choices = index.get((size, suffix))
    if not choices:
        return hold(HOLD_MISSING)
    digest = fingerprint(tmp, name, size, source=True)
    if digest is None:
        return hold(HOLD_UNSAFE)
    for dest in choices.get(digest, ()):
        if suffix in ANCILLARY and PurePosixPath(dest).name != path.name:
            continue
        if dest not in verified:
            verified[dest] = fingerprint(tmp.parent, dest, size)
        if verified[dest] == digest:
            return {"path": name, "action": "delete", "reason": "観光ガイド台帳・収蔵先と一致",
                    "duplicate_path": dest, "sha256": digest}
    return hold(HOLD_MISSING)


# Opt in only for this frozen set of completed experiments. Other rounds and
# guide units still use the original collection-only policy.
BUILD_UNIT = "build_trials_v051"
DLL_SHA = "ca3dbc01dbc24492717011e80f6a51404ca143ae344ca660971d2c983f1e058d"
EXPERIMENTS = {
    "rcsrc/tmp/archive_r01/Astrafora_v000.zip.pending":
        "3371f6536cbd44220cf94219cb5509ee2480d9ced7b617f89d37c46bdbb08f2e",
    "rcsrc2/tmp/archive_r01/Astrafora_v000.zip.pending":
        "653d5f239fdf7c8668d150459e35ebb178323c758c57b16b33f89a25933b4440",
    "rc01/tmp/phonon_r01/steamaudio_4.8.1.zip":
        "4a0aa5ec1176f38f0b0993a37c2259d9e86f27e22d5e24f83ec4c3cb9a1d5449",
    "rc01/tmp/jolt_r01/jolt.tar.gz":
        "4a6b3fed152fd0fa3d9a855f0e8ed06e74ecd5fa1021ae2e1fc3249c30d769bd",
    "restore_v051_r01/Astrafora.exe":
        "f5a1e88ba5a00062466bfbbea7d3065f2000aa026626dd7d9ccb53f39d57271c",
}
BC_DIRS = {"bc7", "lite", "src", "gpu_raw", "gpu_lite", "gpu_bc7", "gpu_mix"}
PACKED_INDEX = "725d313c720ba67fd71df64de5817e7fd78e36c3a913441b68039768917ef43c"


def trial_context(root):
    # Build copies of JPEGs only qualify if the original still exists.
    images = {}
    for area in ("ignis", "air", "market", "guild", "kitchen"):
        folder = root / "resources" / area
        if is_link(folder.lstat()):
            raise ValueError("linked resource directory")
        for p in folder.glob("*.jpg"):
            rel = p.relative_to(root).as_posix()
            images.setdefault((p.name, regular(root, rel).st_size), []).append(rel)
    catalog = "resources/weaves_v001/provenance.json"
    regular(root, catalog)
    ids = {r["id"] for r in json.loads((root / catalog).read_bytes())}
    return ids, images


def classify_trial(row, tmp, pins, context, verified):
    name, size = row["path"], row["bytes"]

    def hold(reason=HOLD_MISC):
        return {"path": name, "action": "hold", "reason": reason}

    def candidate(reason, expected=None):
        actual = fingerprint(tmp, name, size, source=True)
        if not actual or (expected and actual != expected):
            return hold(HOLD_UNSAFE)
        return {"path": name, "action": "delete", "reason": reason}

    if row["record_ref"] or row["symlink"] or not safe_name(name) or size <= 0:
        return hold(HOLD_UNSAFE)
    path = PurePosixPath(name)
    if name.casefold() in pins or any(p.as_posix().casefold() in pins for p in path.parents):
        return hold(HOLD_REF)
    if name in EXPERIMENTS:
        return candidate("完了した復元試験の配布物・SDK の写し（検証時のハッシュ一致）", EXPERIMENTS[name])

    ids, images = context
    parts = path.parts
    if len(parts) == 3 and parts[0] == "bc_r01" and parts[1] in BC_DIRS:
        lengths = {"bc7": {349552, 1398128}, "lite": {174776, 349552, 699064}}
        if (path.suffix == ".bin" and path.stem in ids and
                size in lengths.get(parts[1], {1398100, 5592404})):
            return candidate("圧縮試験で展開・圧縮・GPU 読み戻しした画素列")
        return hold()

    parent = path.parent.as_posix()
    if parent in ("restore_v051_r01/tmp/build_r01", "rc01/tmp/build_r01"):
        match = re.fullmatch(r"sw_([0-9]{1,3})\.bin", path.name)
        if match and int(match[1]) < 120:
            manifest = parent + "/swatches.json"
            if manifest not in verified:
                try:
                    regular(tmp, manifest)
                    data = (tmp / manifest).read_bytes()
                    if hashlib.sha256(data).hexdigest() != PACKED_INDEX:
                        return hold(HOLD_UNSAFE)
                    verified[manifest] = json.loads(data)["images"]
                except (OSError, ValueError):
                    return hold(HOLD_UNSAFE)
            return candidate("復元試験の展開データ（内蔵素材と一致）", verified[manifest][int(match[1])])
    if len(parts) == 2 and re.fullmatch(r"build_r[0-9]{2,3}", parent):
        number = int(parent[7:])
        if not 1 <= number <= 193 or parent != f"build_r{number:02d}":
            return hold()
        if any(pin.startswith(parent + "/") for pin in pins):
            return hold(HOLD_REF)
    elif parent != "rc01/tmp/build_r01":
        return hold()
    if path.name not in ("phonon.dll", "Astrafora.exe", "pixels.exe", "Astrafora.lib", "Astrafora.exp", "ignis.res") and (path.name, size) not in images:
        return hold()
    try:
        for marker in ("main.cpp", "light.cu", "survey.hpp"):
            regular(tmp, parent + "/" + marker)
    except (OSError, ValueError):
        return hold(HOLD_UNSAFE)
    if path.name == "phonon.dll":
        return candidate("旧ビルドの Steam Audio DLL（配布元の固定ハッシュと一致）", DLL_SHA)
    if path.name in ("Astrafora.exe", "pixels.exe", "Astrafora.lib", "Astrafora.exp", "ignis.res"):
        return candidate("旧ビルドのコンパイル・リンク出力")
    for rel in images.get((path.name, size), ()):
        if rel not in verified:
            verified[rel] = fingerprint(tmp.parent, rel, size)
        digest = verified[rel]
        if digest and fingerprint(tmp, name, size, source=True) == digest:
            return {"path": name, "action": "delete", "reason": "旧ビルドの JPEG と開発素材が一致",
                    "duplicate_path": rel, "sha256": digest}
    return hold()


# Historical shooting rounds and exclusive frame bounds. Do not infer that a
# directory contains disposable frames just because its files are numbered.
PREVIEW_UNIT = "preview_frames_v051"
PREVIEW_COUNTS = {
    "airfilm_r01": 384,
    "astrofilm_r01": 576,
    "astrofilm_r02": 576,
    "bakery_film_r01": 432,
    "cloudfilm_r01": 576,
    "craftfilm45_a": 288,
    "dayclock_r01": 1152,
    "dayrise_r01": 1152,
    "daysouth_r01": 1152,
    "daywater_r01": 1152,
    "dutyfilm_r01": 576,
    "dutyfilm_r02": 576,
    "echo_film_r105/arch": 288,
    "echo_film_r105/cafe": 288,
    "echo_film_r105/corner": 288,
    "glasswalk_r03": 360,
    "gullyfilm_r01": 480,
    "gust_calm_r97": 480,
    "gust_front_r98": 960,
    "gust_gale_r97": 480,
    "hillwatch_r01": 288,
    "ignis_flags_r01": 144,
    "ignis_frames_r01": 1171,
    "kitchenfilm_r01": 480,
    "loom_walk_r01": 756,
    "lounge_frames_r01": 756,
    "morning_frames_r01": 1494,
    "oven_film_r01": 672,
    "plantwalk_r02": 192,
    "practice_frames_r01": 1437,
    "practice_frames_r02": 1437,
    "shiftfilm_r01": 480,
    "shopfilm44_a": 288,
    "shower_film_r01": 504,
    "silver_film_r01": 504,
    "skyfilm_r01": 576,
    "skywatch_r01": 432,
    "skywatch_r02": 288,
    "skywatch_r03": 288,
    "spout_film_r01": 432,
    "starfilm_r01": 576,
    "starwatch_r01": 288,
    "sunfilm_r01": 576,
    "sunwatch_r01": 432,
    "treewalk_r02": 288,
    "twinFilm_r01": 480,
    "visitfilm_r115": 432,
    "visitfilm_r117": 432,
    "walk_film_r01": 576,
    "watchstone_r01": 648,
    "watchtower_r01": 648,
    "watchwater_r01": 648,
    "windfall_film_r01": 504,
}
WIND_ROUND = "wind_r02"  # tools/wind_review.py: six scenes, two modes, 144 frames each
NEW_ROUND = re.compile(r"video_frames_[a-z0-9][a-z0-9_]*_r[0-9]{2,}")

# Only final film mixes go next to future frames. Original clips, standalone
# comparisons and runtime PCM are never selected by extension.
MIX = re.compile(r"mix(?:_[a-z0-9]+)*\.(?:wav|s16le|mp3)")
AUDIO_UNIT = "preview_audio_v051"
FILM_AUDIO = {
    "ignis_walk_r01.wav",
    "ignis_walk_r02.wav",
    "morning_walk_r01.wav",
    "morning_walk_r02.wav",
    "morning_walk_r03.wav",
    "morning_walk_r04.wav",
    "practice_walk_r01.wav",
    "practice_walk_r02.wav",
    "practice_walk_r03.wav",
    "sound_r03/walk.wav",
}
# These rounds already belong to completed units. A second pass is confined
# to named audio held in their previous successful tmp-only execution.
HELD_AUDIO = {
    BUILD_UNIT: ("20261218_235011", "8ca01c73105592f200dad7699c7a6b509ab4ec366ac20fc859a26ecbaa55335f", {
        "build_r182/hear.mp3", "build_r184/hear.mp3",
        "build_r169/Watch.wav", "build_r170/Watch.wav", "build_r177/Hearth.wav",
        "build_r182/Apron.wav", "build_r184/Bench.wav", "build_r186/Tables.wav",
    }),
    PREVIEW_UNIT: ("20261218_231824", "22beaa3d810713f2a8c151d60ffa8731be9cffa2367b4206a4a865f016a445df", {
        "gust_calm_r97/street.s16le", "gust_front_r98/street.s16le", "gust_gale_r97/street.s16le",
    }),
}


def held_audio(tmp, unit, targets):
    stamp, plan_hash, names = HELD_AUDIO[unit]
    if not {n.rpartition("/")[0] for n in names}.issubset(targets):
        raise ValueError("missing audio rounds")
    rel = f"_janitor/{stamp}_result.json"
    regular(tmp, rel)
    result = json.loads((tmp / rel).read_bytes())
    if (result["unit"] != unit or result["plan_hash"] != plan_hash or result["partial"]
            or result["errors"] or not result["tmp_only"] or Path(result["folder"]) != ROOT
            or not names.issubset(result["held"])):
        raise ValueError("missing successful prior cleanup for preview audio")
    return names


def preview_decision(row, tmp, pins, kind):
    name = row["path"]
    held = {"path": name, "action": "hold", "reason": "対象外または保護対象"}
    if (not kind or not safe_name(name) or row["record_ref"] or row["symlink"]
            or name.casefold() in pins):
        return held
    try:
        info = regular(tmp, name)
        if (info.st_size != row["bytes"] or
                getattr(info, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_READONLY):
            raise ValueError("changed or protected file")
    except (OSError, ValueError):
        return dict(held, reason=HOLD_UNSAFE)
    return {"path": name, "action": "delete", "reason": "開発試写用の" + kind}


def audio_items(req, tmp):
    if not req["release_hold"] or (req["mode"] == "plan" and not req["tmp_only"]):
        raise ValueError("preview audio requires --release-hold and tmp-only planning")
    unit, targets = req["unit"], set(req["targets"])
    if unit == AUDIO_UNIT:
        if not targets or not targets <= FILM_AUDIO:
            raise ValueError("unexpected audio target")
        names = targets
    else:
        names = held_audio(tmp, unit, targets)
    pins = references(ROOT)
    for row in req["items"]:
        yield preview_decision(row, tmp, pins, "音声中間ファイル" if row["path"] in names else None)


def preview_items(req, tmp):
    legacy = req.get("unit") == PREVIEW_UNIT
    targets = set(req["targets"])
    if not targets or any(
        (t not in PREVIEW_COUNTS and t != WIND_ROUND) if legacy else not NEW_ROUND.fullmatch(t)
        for t in targets
    ):
        raise ValueError("unregistered preview frame scope")
    if req["mode"] == "plan" and not (req["tmp_only"] and req["release_hold"]):
        raise ValueError("preview plans require --tmp-only --release-hold")
    # README examples name the FFmpeg input directory and %d.png. Protect
    # references to actual individual frames, not the command template.
    pins = references(ROOT)
    for row in req["items"]:
        name = row["path"]
        parent, _, leaf = name.rpartition("/")
        if parent not in targets:
            yield preview_decision(row, tmp, pins, None)
            continue
        if not legacy and MIX.fullmatch(leaf):
            yield preview_decision(row, tmp, pins, "動画用ミックス音声")
            continue
        if parent == WIND_ROUND:
            match = re.fullmatch(r"[0-5]_(?:rigid|flex)_(0|[1-9][0-9]{0,2})\.png", leaf)
            limit = 144
        else:
            match = re.fullmatch(r"(0|[1-9][0-9]{0,8})\.png", leaf)
            limit = PREVIEW_COUNTS[parent] if legacy else None
        frame = match and (limit is None or int(match[1]) < limit)
        yield preview_decision(row, tmp, pins, "連番 PNG。ガイド掲載時は再撮影" if frame else None)


def respond(req):
    if (req["interface"] != INTERFACE or "duplicate_path" not in req["capabilities"]
            or req["mode"] not in ("audit", "plan") or req["write_policy"] != "none"
            or req["project_key"] != "astrafora_city" or Path(req["folder"]) != ROOT
            or Path(req["tmp"]) != ROOT / "tmp"):
        raise ValueError("wrong classifier interface or project")
    tmp = ROOT / "tmp"
    if any(is_link(p.lstat()) for p in (tmp, ROOT)):
        raise ValueError("linked production or tmp folder")
    unit = req.get("unit")
    if (unit == AUDIO_UNIT or (unit in HELD_AUDIO and req.get("release_hold")
            and any(row["path"] in HELD_AUDIO[unit][2] for row in req["items"]))):
        return {"interface": INTERFACE, "items": list(audio_items(req, tmp))}
    if (unit == PREVIEW_UNIT or re.fullmatch(r"preview_frames_[a-z0-9_]+", unit or "")
            or (not unit and len(req["targets"]) == 1 and NEW_ROUND.fullmatch(req["targets"][0]))):
        return {"interface": INTERFACE, "items": list(preview_items(req, tmp))}
    if req.get("unit") == BUILD_UNIT:
        if req.get("release_hold") or (req["mode"] == "plan" and not req.get("tmp_only")):
            raise ValueError("build trials require tmp-only and never release holds")
        pins, context, verified = references(ROOT), trial_context(ROOT), {}
        return {"interface": INTERFACE,
                "items": [classify_trial(row, tmp, pins, context, verified) for row in req["items"]]}
    index, pins, verified = catalogue(ROOT), references(ROOT), {}
    return {"interface": INTERFACE,
            "items": [classify(row, tmp, index, pins, verified) for row in req["items"]]}


if __name__ == "__main__":
    answer = respond(json.load(sys.stdin.buffer))
    sys.stdout.buffer.write(json.dumps(answer, ensure_ascii=False).encode("utf-8"))
