#!/usr/bin/env python3
"""Wrap every compiled function that isn't in config/decompiled.txt in
`#ifdef NONMATCHING`, so the build only links verified functions.

    tools/fence_unlisted.py [src/main/item.cpp ...]   (default: every src/**/*.cpp)

Used to rescue work left by an interrupted run: unlisted functions would
otherwise clash with their asm versions at link time.
"""

import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402
from permute import extract_function  # noqa: E402


def main():
    srcs = [Path(a) for a in sys.argv[1:]] or sorted(p for p in (ROOT / "src").rglob("*.cpp") if "perm" not in p.relative_to(ROOT / "src").parts)
    listed = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
              if l.strip() and not l.startswith("#")}
    obj = ROOT / "build" / "fence.o"
    for src in srcs:
        subprocess.check_call([str(ROOT / "tools" / "ee-cc"), "-O2", "-G8", "-ffunction-sections",
                               "-c", str(src), "-o", str(obj)], cwd=ROOT)
        syms = [s.name for s in ELFFile(open(obj, "rb")).get_section_by_name(".symtab").iter_symbols()
                if s["st_info"]["type"] == "STT_FUNC" and s["st_info"]["bind"] != "STB_LOCAL"
                and s.name not in listed]
        text = src.read_text()
        for sym in syms:
            d = demangle(sym)
            name = f"{d.cls}::{d.name}" if d.cls else (d.name or sym)
            body = extract_function(text, name)
            text = text.replace(body, "#ifdef NONMATCHING\n// unverified: left by an interrupted run\n"
                                + body + "\n#endif", 1)
            print(f"fenced {sym} in {src}")
        src.write_text(text)


if __name__ == "__main__":
    main()
