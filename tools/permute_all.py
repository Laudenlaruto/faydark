#!/usr/bin/env python3
"""Run decomp-permuter on every NONMATCHING draft, one after another.

    tools/permute_all.py [--minutes 10] [-j 16]

Meant for the compute worker (tools/worker/): finds functions that are written
in src/ but not listed in config/decompiled.txt, permutes each for a fixed time
budget, and writes build/permute/summary.json:

    {"cdProcess__Fv": {"src": "src/main/resource.cpp", "best": 0, "match": "build/permute/cdProcess__Fv/MATCH.c"}, ...}

A score of 0 means an exact match: MATCH.c holds the winning function body to
paste back into the source (then confirm with tools/match.py and the build).
"""

from __future__ import annotations

import argparse
import json
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "permute"


def drafts():
    """(mangled name, source) for functions compiled under NONMATCHING only."""
    done = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
            if l.strip() and not l.startswith("#")}
    out = []
    for src in sorted((ROOT / "src").rglob("*.cpp")):
        if "#ifdef NONMATCHING" not in src.read_text():
            continue
        obj = ROOT / "build" / "permute" / (src.stem + ".nm.o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        subprocess.check_call([str(ROOT / "tools" / "ee-cc"), "-O2", "-G8", "-DNONMATCHING",
                               "-ffunction-sections", "-c", str(src), "-o", str(obj)], cwd=ROOT)
        e = ELFFile(open(obj, "rb"))
        for s in e.get_section_by_name(".symtab").iter_symbols():
            if s["st_info"]["type"] == "STT_FUNC" and s.name not in done:
                out.append((s.name, str(src.relative_to(ROOT))))
    return out


def best_output(d: Path):
    best = None
    for o in d.glob("output-*"):
        m = re.match(r"output-(\d+)-", o.name)
        if m and (best is None or int(m.group(1)) < best[0]):
            best = (int(m.group(1)), o)
    return best


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--minutes", type=float, default=10)
    ap.add_argument("-j", type=int, default=16)
    args = ap.parse_args()

    summary_path = OUT / "summary.json"
    summary = json.loads(summary_path.read_text()) if summary_path.exists() else {}
    for sym, src in drafts():
        if summary.get(sym, {}).get("best") == 0:
            continue
        print(f"== {sym} ({src}), {args.minutes} min", flush=True)
        try:
            subprocess.run([sys.executable, str(ROOT / "tools" / "permute.py"), src, sym, "-j", str(args.j),
                            "--stop-on-zero"], cwd=ROOT, timeout=args.minutes * 60,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        except subprocess.TimeoutExpired:
            pass
        d = OUT / sym
        best = best_output(d)
        entry = {"src": src, "best": best[0] if best else None, "time": int(time.time())}
        if best and best[0] == 0:
            shutil.copy(best[1] / "source.c", d / "MATCH.c")
            entry["match"] = str((d / "MATCH.c").relative_to(ROOT))
        summary[sym] = entry
        summary_path.write_text(json.dumps(summary, indent=1))
        print(f"   best score: {entry['best']}", flush=True)


if __name__ == "__main__":
    main()
