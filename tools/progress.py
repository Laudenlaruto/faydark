#!/usr/bin/env python3
"""Decompilation progress: bytes of code built from C/C++ vs. disassembly."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gen_config import load_decompiled  # noqa: E402

TEXT = 0x31B510 - 0x100000      # .text (game, engine, libraries)
SRS = 0x0118E53C - 0x01000000   # contiguous code block of .srs
GAME_CODE = TEXT + SRS

done = sum(end - start for start, (end, _) in load_decompiled().items())
print(f"decompiled: {done:,} / {GAME_CODE:,} code bytes ({100 * done / GAME_CODE:.3f}%)")
print(f"functions:  {len(load_decompiled())} ranges in config/decompiled.txt")
