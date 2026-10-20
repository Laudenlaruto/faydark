#!/usr/bin/env python3
"""Decompilation progress: bytes of code built from C/C++ vs. disassembly."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import json  # noqa: E402

TEXT = 0x31B510 - 0x100000      # .text (game, engine, libraries)
SRS = 0x0118E53C - 0x01000000   # contiguous code block of .srs
GAME_CODE = TEXT + SRS

runs = json.loads((ROOT / "build" / "decompiled.json").read_text())
done = sum(r["end"] - r["start"] for r in runs.values())
nfunc = sum(len(r["symbols"]) for r in runs.values())
print(f"decompiled: {done:,} / {GAME_CODE:,} code bytes ({100 * done / GAME_CODE:.3f}%)")
print(f"functions:  {nfunc} matched, in {len(runs)} runs (config/decompiled.txt)")
