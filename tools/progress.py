#!/usr/bin/env python3
"""Decompilation progress: bytes of code built from C/C++ vs. disassembly."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import json  # noqa: E402
import re  # noqa: E402

TEXT = 0x31B510 - 0x100000      # .text (game, engine, libraries)
SRS = 0x0118E53C - 0x01000000   # contiguous code block of .srs
GAME_CODE = TEXT + SRS

runs = json.loads((ROOT / "build" / "decompiled.json").read_text())
# the total is the main code only; matched code stored elsewhere (template functions between the data of .srs) is counted apart
main = [r for r in runs.values() if 0x100000 <= r["start"] < 0x31B510 or 0x01000000 <= r["start"] < 0x0118E53C]
# functions whose source has an inferred detail (config/inferred.txt) are given apart, not as matched
inferred = {line.split()[0] for line in (ROOT / "config" / "inferred.txt").read_text().splitlines() if line.strip() and line[0] != "#"}
sizes = {m[1]: int(m[2], 16) for m in re.finditer(r"(?m)^(\S+) = \S+; // type:func size:(0x[0-9A-Fa-f]+)",
                                                 (ROOT / "config" / "symbol_addrs.txt").read_text(errors="replace"))}
inferred_bytes = sum(sizes[n] for n in inferred)
built = sum(r["end"] - r["start"] for r in main)
done = built - inferred_bytes
other = sum(r["end"] - r["start"] for r in runs.values()) - built
nfunc = sum(len(r["symbols"]) for r in runs.values()) - len(inferred)
nmain = sum(len(r["symbols"]) for r in main) - len(inferred)
print(f"decompiled: {done:,} / {GAME_CODE:,} code bytes ({100 * done / GAME_CODE:.3f}%)")
print(f"functions:  {nfunc} matched, in {len(runs)} runs (config/decompiled.txt)")
print(f"outside the main code: {nfunc - nmain} of those functions, {other:,} bytes (not in the percentage)")
print(f"inferred:   {len(inferred)} more functions, {inferred_bytes:,} bytes: exact, but a detail of the source is a guess (config/inferred.txt; not in the numbers above)")
