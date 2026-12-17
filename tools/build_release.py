#!/usr/bin/env python3
"""
Build the KDAM release files and update package_kdam_index.json.

    python3 tools/build_release.py 1.0.0 --repo kakada4life/kdam-arduino

Creates in ./dist:
    kdam-esp32-<version>.zip   the board package (Boards Manager downloads this)
    Kdam-<version>.zip         the Arduino library (Sketch > Include Library > Add .ZIP)

Then adds (or replaces) the <version> entry in package_kdam_index.json with the
right URL, SHA-256 checksum and size. Older versions stay in the index so users
can still pick them in the Boards Manager.

The zips are reproducible: the same sources always give the same bytes, so the
checksum computed on your computer matches the one computed by GitHub Actions.
"""
import argparse
import hashlib
import json
import re
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PLATFORM_DIR = ROOT / "platform"
LIBRARY_DIR = ROOT / "library"
INDEX_FILE = ROOT / "package_kdam_index.json"

PACKAGE_NAME = "kdam"          # vendor part of the FQBN: kdam:esp32:kdam_esp32s3
ARCHITECTURE = "esp32"         # must match the referenced esp32:esp32 core
PLATFORM_TITLE = "KDAM Development"  # Boards Manager entry AND Tools > Board submenu
FIXED_DATE = (2024, 1, 1, 0, 0, 0)


def set_property(text: str, key: str, value: str) -> str:
    new, n = re.subn(rf"^{re.escape(key)}=.*$", f"{key}={value}", text, flags=re.M)
    if n != 1:
        sys.exit(f"could not find '{key}=' exactly once")
    return new


def add_file(zf: zipfile.ZipFile, arcname: str, data: bytes) -> None:
    info = zipfile.ZipInfo(arcname, date_time=FIXED_DATE)
    info.compress_type = zipfile.ZIP_DEFLATED
    info.external_attr = 0o644 << 16
    zf.writestr(info, data)


def make_zip(src: Path, top: str, out: Path, patch: dict) -> None:
    """Zip src/ into out, under folder top/. patch maps a relative path to a
    function that rewrites the file's text (used to stamp the version)."""
    files = sorted(p for p in src.rglob("*") if p.is_file() and not p.name.startswith("."))
    with zipfile.ZipFile(out, "w") as zf:
        for path in files:
            rel = path.relative_to(src).as_posix()
            data = path.read_bytes()
            if rel in patch:
                data = patch[rel](data.decode()).encode()
            add_file(zf, f"{top}/{rel}", data)


def sha256_and_size(path: Path):
    return "SHA-256:" + hashlib.sha256(path.read_bytes()).hexdigest(), str(path.stat().st_size)


def board_names() -> list:
    text = (PLATFORM_DIR / "boards.txt").read_text()
    return [{"name": m} for m in re.findall(r"^[A-Za-z0-9_]+\.name=(.+)$", text, flags=re.M)]


def version_key(v: str):
    return [int(x) if x.isdigit() else x for x in re.split(r"[.\-+]", v)]


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("version", help="for example 1.0.0 (no leading v)")
    ap.add_argument("--repo", required=True, help="GitHub owner/repo, e.g. me/kdam-arduino")
    ap.add_argument("--dist", default=str(ROOT / "dist"))
    ap.add_argument("--index", default=str(INDEX_FILE),
                    help="index file to update (default: package_kdam_index.json in this repo)")
    args = ap.parse_args()
    index_file = Path(args.index)

    version = args.version.lstrip("v")
    if not re.fullmatch(r"\d+\.\d+\.\d+([\-+][0-9A-Za-z.\-]+)?", version):
        sys.exit(f"'{version}' is not a semantic version like 1.2.3")

    dist = Path(args.dist)
    dist.mkdir(parents=True, exist_ok=True)
    repo_url = f"https://github.com/{args.repo}"

    # 1) Board package zip
    platform_zip = dist / f"kdam-esp32-{version}.zip"
    make_zip(PLATFORM_DIR, f"kdam-esp32-{version}", platform_zip,
             {"platform.txt": lambda t: set_property(t, "version", version)})

    # 2) Library zip (top folder must be the library name)
    library_zip = dist / f"Kdam-{version}.zip"
    make_zip(LIBRARY_DIR, "Kdam", library_zip,
             {"library.properties": lambda t: set_property(t, "version", version)})

    # 3) Update the Boards Manager index
    checksum, size = sha256_and_size(platform_zip)
    entry = {
        "name": PLATFORM_TITLE,
        "architecture": ARCHITECTURE,
        "version": version,
        "category": "Contributed",
        "help": {"online": repo_url},
        "url": f"{repo_url}/releases/download/v{version}/{platform_zip.name}",
        "archiveFileName": platform_zip.name,
        "checksum": checksum,
        "size": size,
        "boards": board_names(),
        # Compiler, core and tools all come from Espressif's esp32:esp32
        # platform, which the user installs first.
        "toolsDependencies": [],
    }

    if index_file.exists():
        index = json.loads(index_file.read_text())
    else:
        index = {"packages": []}
    pkgs = [p for p in index["packages"] if p.get("name") == PACKAGE_NAME]
    if pkgs:
        pkg = pkgs[0]
    else:
        pkg = {"name": PACKAGE_NAME, "platforms": [], "tools": []}
        index["packages"].append(pkg)
    pkg.update({
        "maintainer": "KDAM",
        "websiteURL": repo_url,
        "email": "",
        "help": {"online": repo_url},
    })
    pkg.setdefault("tools", [])
    platforms = [p for p in pkg.get("platforms", []) if p.get("version") != version]
    platforms.append(entry)
    platforms.sort(key=lambda p: version_key(p["version"]), reverse=True)
    pkg["platforms"] = platforms

    index_file.write_text(json.dumps(index, indent=2) + "\n")

    print(f"{platform_zip.name}  {size} bytes  {checksum}")
    lib_sum, lib_size = sha256_and_size(library_zip)
    print(f"{library_zip.name}  {lib_size} bytes  {lib_sum}")
    print(f"updated {index_file}")


if __name__ == "__main__":
    main()
