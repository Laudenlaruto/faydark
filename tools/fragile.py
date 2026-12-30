#!/usr/bin/env python3
"""Functions whose code depends on unrelated text before them.

    tools/fragile.py src/main/gameobject.cpp [name...]   # only functions containing a name
    tools/fragile.py src/main/gameobject.cpp --pads 16   # more layouts (default 8)

GCC 2.96's CSE hashes a symbol by the address of its name in memory, so how much
text the compiler has read before a function (declarations, drafts, even the
file's path) can change the code it picks for that function. A function matched
in one layout can then come out different after an edit elsewhere in the file
(compareStatePackets, 2026-10-30: `partners[idx].f44D7 = 1` matched in about half
of the layouts).

This compiles the file like the build does (relative path, build flags, no
-DNONMATCHING), then again with unused declarations put in front (-include, more
for each layout), and lists every function whose assembly changes. A function of
config/decompiled.txt whose code changes in most layouts is MATCHED BY LUCK: the
next edit above it will likely break it. Write it another way until it is no
longer listed (a pointer to the element, a local, a cast), or declare the global
it indexes near the top of the file (only the text before a name's first
appearance moves it: `player` for msg_poke, 2026-10-30). One that changes in a
few layouts only has the usual outcome and can stay. Exit status 1 when there is luck.
"""

from __future__ import annotations

import re
import shlex
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from eecc import DEFAULT_CFLAGS, GCC, ee_run, file_flags, split_functions  # noqa: E402
from gcc2_demangle import demangle  # noqa: E402

OUT = ROOT / "build" / "fragile"


def compile_bodies(src: Path, tag: str, extra: list[str]) -> dict[str, str]:
    """{function: its assembly from the label to .end}"""
    s_file = OUT / f"{src.stem}.{tag}.s"
    flags = shlex.split(DEFAULT_CFLAGS) + [f for f in file_flags(src) if not f.startswith(("--source-path=", "--externs-behind"))] + extra
    r = ee_run([str(GCC), *flags, "-ffunction-sections", "-S", str(src.relative_to(ROOT)),
                "-o", str(s_file.relative_to(ROOT))])
    if r.returncode != 0:
        sys.exit(r.stderr)
    out = {}
    for name, text in split_functions(s_file.read_text(errors="replace"), src.stem):
        m = re.search(rf"(?m)^{re.escape(name)}:", text)
        out[name] = text[m.start():] if m else text
    return out


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    pads = 8
    if "--pads" in args:
        i = args.index("--pads")
        pads = int(args[i + 1])
        del args[i:i + 2]
    src = (ROOT / args[0]).resolve() if not Path(args[0]).is_absolute() else Path(args[0])
    only = args[1:]
    OUT.mkdir(parents=True, exist_ok=True)

    jobs = [("base", [])]
    for n in range(1, pads + 1):
        pad = OUT / f"pad{n}.h"
        # GCC allocates in chunks: a few bytes only move what shares the first chunk, so the pads also grow
        pad.write_text("".join(f"extern int fragile_pad_{i}_{'x' * (5 * n)};\n" for i in range(n * n)))
        jobs.append((f"pad{n}", ["-include", str(pad.relative_to(ROOT))]))
    with ThreadPoolExecutor(max_workers=4) as pool:
        results = list(pool.map(lambda j: compile_bodies(src, *j), jobs))
    base, others = results[0], results[1:]

    listed = set()
    dec = ROOT / "config" / "decompiled.txt"
    for line in dec.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            listed.add(line.split()[0])

    found = lucky = 0
    for name, body in base.items():
        pretty = demangle(name).pretty
        if only and not any(k in name or k in pretty for k in only):
            continue
        changed = sum(1 for o in others if o.get(name) != body)
        if changed:
            found += 1
            if name not in listed:
                mark = "draft/unlisted"
            elif 2 * changed > pads:  # most layouts give other code: this one is the rare outcome
                lucky += 1
                mark = "MATCHED BY LUCK"
            else:
                mark = "matched, the usual outcome"
            print(f"{pretty}: differs in {changed} of {pads} layouts ({mark})")
    print(f"{found} layout-dependent function(s) in {src.relative_to(ROOT)}")
    return 1 if lucky else 0


if __name__ == "__main__":
    sys.exit(main())
