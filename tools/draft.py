#!/usr/bin/env python3
"""First-draft C for a function, from its disassembly, using m2c (mipsee target).

    tools/draft.py lumpUnload__FPv [more mangled names...]

The draft is a starting point, not matching code: rename the m2c temporaries,
replace raw offsets with the real struct fields and use the types from the
unit's header, then iterate with tools/match.py.
m2c is cloned into tools/ext/m2c (see tools/get_ext_tools.sh).
"""

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
M2C = ROOT / "tools" / "ext" / "m2c" / "m2c.py"


def find(name: str):
    for f in sorted((ROOT / "asm").rglob("*.s")):
        if f"glabel {name}\n" in f.read_text(errors="replace"):
            return f
    return None


def main():
    if not M2C.exists():
        sys.exit("m2c not found: run tools/get_ext_tools.sh")
    for name in sys.argv[1:]:
        f = find(name)
        if f is None:
            print(f"// {name}: not found in asm/ (already decompiled, or wrong name?)")
            continue
        print(f"// m2c draft of {name} from {f.relative_to(ROOT)}")
        r = subprocess.run([sys.executable, str(M2C), "-t", "mipsee-gcc-c", "--function", name, str(f)],
                           capture_output=True, text=True)
        print(r.stdout if r.returncode == 0 else r.stderr)


if __name__ == "__main__":
    main()
