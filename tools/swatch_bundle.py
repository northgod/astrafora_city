"""Runtime texture library. Restore reads only RCDATA from a verified viewer."""
from hashlib import sha256
import json
from pathlib import Path

FINE = {"plate", "spines", "lidmarks", "ledger"}


def codec(row, mode):
    if mode == "standard":
        return 0
    if mode not in ("mixed", "bc7"):
        raise ValueError("Unknown swatch mode")
    return 7 if (mode == "bc7" or row["surface"] in ("透過", "黒地") or
                 row["id"].startswith("sign_") or row["id"] in FINE) else 1


def index(mode, catalog, images, river=None, visitors=None):
    info = dict(schema=1, mode=mode, catalog=sha256(catalog).hexdigest(),
                images=[sha256(p.read_bytes()).hexdigest() for p in images])
    if river is not None:
        info["river_scales"] = sha256(river.read_bytes()).hexdigest()
    if visitors is not None:
        if river is None:
            raise ValueError("Visitor skins require the river atlas")
        info["visitor_skins"] = sha256(visitors.read_bytes()).hexdigest()
    return json.dumps(info, sort_keys=True).encode("ascii")


def restore(viewer, release, catalog, output=None, *, require_river=False, require_visitors=False):
    import ctypes as ct
    from ctypes import wintypes as win
    viewer = Path(viewer).resolve()
    if sha256(viewer.read_bytes()).hexdigest() != release["sha256"]["Astrafora.exe"]:
        raise ValueError("Viewer does not match release.json")
    kernel = ct.WinDLL("kernel32", use_last_error=True)
    def api(name, result, *args):
        fn = getattr(kernel, name)
        fn.restype, fn.argtypes = result, args
        return fn
    ptr = ct.c_void_p
    open_data = api("LoadLibraryExW", ptr, win.LPCWSTR, ptr, win.DWORD)
    find = api("FindResourceW", ptr, ptr, ptr, ptr)
    size = api("SizeofResource", win.DWORD, ptr, ptr)
    load = api("LoadResource", ptr, ptr, ptr)
    lock = api("LockResource", ptr, ptr)
    close = api("FreeLibrary", win.BOOL, ptr)
    handle = open_data(str(viewer), None, 0x02)  # LOAD_LIBRARY_AS_DATAFILE, no executable code
    if not handle:
        raise ct.WinError(ct.get_last_error())
    try:
        def resource(number):
            item = find(handle, number, 10)
            length = size(handle, item) if item else 0
            obj = load(handle, item) if length else None
            addr = lock(obj) if obj else None
            if not addr:
                raise ValueError(f"Missing swatch resource {number}")
            return ct.string_at(addr, length)

        raw = resource(499)
        info = json.loads(raw)
        rows = json.loads(catalog)
        if (info["schema"] != 1 or len(info["images"]) != len(rows) or len(rows) != 120
                or info["catalog"] != sha256(catalog).hexdigest()
                or info["mode"] != release["swatches"]["mode"]):
            raise ValueError("Embedded library does not match release or catalog")
        items = []
        for i, row in enumerate(rows):
            data = resource(500+i)
            bc = codec(row, info["mode"])
            if (sha256(data).hexdigest() != info["images"][i] or
                    (bc and data[:5] != b"ASW1"+bytes([bc])) or
                    (not bc and not data.startswith((b"\x89PNG", b"\xff\xd8")))):
                raise ValueError(f"Invalid texture {i}")
            items.append(data)
        # Separate from the original 12x10 contact sheet. Older releases
        # have no fish resource and keep their original manifest and IDs.
        if (require_river or "visitor_skins" in info) and "river_scales" not in info:
            raise ValueError("Viewer is missing the river atlas")
        if require_visitors and "visitor_skins" not in info:
            raise ValueError("Viewer is missing the visitor atlas")
        for number, key in ((620, "river_scales"), (621, "visitor_skins")):
            if key not in info:
                continue
            data = resource(number)
            signature = b"\x89PNG" if info["mode"] == "standard" else b"ASW1\x07\x0a\x00\x00"
            if not data.startswith(signature) or sha256(data).hexdigest() != info[key]:
                raise ValueError("Invalid texture " + key)
            items.append(data)
        if output:
            (output / "swatches.json").write_bytes(raw)
            for i, data in enumerate(items):
                (output / f"sw_{i}.bin").write_bytes(data)
        return info["mode"]
    finally:
        close(handle)
