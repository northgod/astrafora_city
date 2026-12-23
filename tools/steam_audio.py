"""Stage the pinned Steam Audio C interface and the redistributable x64 runtime."""
import hashlib
from pathlib import Path
import subprocess
import sys
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[1]
CACHE = ROOT / "Lib/phonon_r01"
VERSION = "4.8.1"
SDK = f"steamaudio_{VERSION}.zip"
DLL_HASH = "ca3dbc01dbc24492717011e80f6a51404ca143ae344ca660971d2c983f1e058d"


def verify(data, expected, name):
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f"Steam Audio SHA-256 mismatch: {name}")


def acquire(name, url, digest):
    path = CACHE / name
    if path.exists():
        if path.is_symlink() or path.resolve() != path or not path.is_file():
            raise ValueError(f"Invalid cache file: {path}")
        verify(path.read_bytes(), digest, name)
    else:
        print(f"Fetching {name} from Valve", flush=True)
        data = subprocess.check_output(["curl.exe", "--silent", "--show-error", "--fail",
            "--location", "--proto", "=https", "--connect-timeout", "25", "--max-time", "360", url])
        verify(data, digest, name)
        with path.open("xb") as out:
            out.write(data)
    return path


def stage(build):
    if build.resolve() != build or build.parent != ROOT / "tmp" or not build.is_dir():
        raise ValueError("Use a fresh local build under tmp")
    if CACHE.resolve() != CACHE:
        raise ValueError("Use a local SDK cache")
    CACHE.mkdir(parents=True, exist_ok=True)
    sdk = acquire(SDK, f"https://github.com/ValveSoftware/steam-audio/releases/download/v{VERSION}/{SDK}",
        "4a0aa5ec1176f38f0b0993a37c2259d9e86f27e22d5e24f83ec4c3cb9a1d5449")
    license_file = acquire("SteamAudio-LICENSE.txt",
        f"https://raw.githubusercontent.com/ValveSoftware/steam-audio/v{VERSION}/LICENSE.md",
        "cfc7749b96f63bd31c3c42b5c471bf756814053e847c10f3eb003417bc523d30")
    with ZipFile(sdk) as archive:
        files = {
            "phonon.h": archive.read("steamaudio/include/phonon.h"),
            "phonon_version.h": archive.read("steamaudio/include/phonon_version.h"),
            "phonon.dll": archive.read("steamaudio/lib/windows-x64/phonon.dll"),
            "SteamAudio-LICENSE.txt": license_file.read_bytes(),
            "SteamAudio-THIRDPARTY.md": archive.read("steamaudio/THIRDPARTY.md"),
        }
    verify(files["phonon.dll"], DLL_HASH, "phonon.dll")
    for name, data in files.items():
        with (build / name).open("xb") as out:
            out.write(data)
    print(f"Steam Audio {VERSION} Windows x64 verified")


if __name__ == "__main__":
    stage(Path(sys.argv[1]))
