#!/usr/bin/env python3
"""Extract your copy of Champions of Norrath (USA) into iso/.

    python3 tools/extract_iso.py "/path/to/Champions of Norrath (USA).iso"

Uses bsdtar (ships with macOS and most Linux distros) to read the ISO9660
filesystem, then verifies the main executable is the expected retail build.
Nothing from the disc is ever committed: iso/ is gitignored.
"""

from __future__ import annotations

import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXPECTED = {
    "SLUS_205.65": "89fc400cf533d3eacca4264c8c315ad30d9fd735",
}


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    iso = Path(sys.argv[1]).expanduser()
    if not iso.is_file():
        sys.exit(f"not a file: {iso}")
    tar = shutil.which("bsdtar") or shutil.which("tar")
    out = ROOT / "iso"
    out.mkdir(exist_ok=True)
    print(f"extracting {iso.name} -> {out}/ (about 4.2 GB)")
    subprocess.check_call([tar, "-xf", str(iso), "-C", str(out)])
    for p in out.rglob("*"):
        p.chmod(p.stat().st_mode | 0o200)  # ISO files come out read-only
    for name, sha in EXPECTED.items():
        got = hashlib.sha1((out / name).read_bytes()).hexdigest()
        if got != sha:
            sys.exit(f"{name}: sha1 {got} does not match the supported build ({sha})")
        print(f"{name}: OK ({sha})")


if __name__ == "__main__":
    main()
