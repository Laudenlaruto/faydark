#!/usr/bin/env python3
"""Look for compiler flags the retail build used and ours doesn't.

    tools/flag_audit.py [-j 12] [--flags "variant;variant;..."] [files...]

Twice now a whole class of "hard" functions was a missing global flag
(-ffast-math for sqrt, -mno-check-zero-division for div). This compiles every
source file that has NONMATCHING drafts (or the given files) with the current
flags and with each variant, scores every function by aligned similarity to
retail (tools/match.py), and reports per variant:

  fixed    drafts that match with the variant
  better / worse   drafts whose aligned score goes up / down
  broken   functions listed in config/decompiled.txt that stop matching

A variant that fixes or improves drafts without breaking anything is a
candidate global flag; one that helps a few files but breaks others may be a
per-file flag of the original build. Results: build/flag_audit.json.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from eecc import DEFAULT_CFLAGS  # noqa: E402

PY = str(ROOT / ".venv" / "bin" / "python")
WORK = ROOT / "build" / "flag_audit"

# Each variant: (label, flags added to DEFAULT_CFLAGS, flags removed from it).
VARIANTS = [
    ("-O1", "-O1", "-O2"), ("-O3", "-O3", "-O2"), ("-Os", "-Os", "-O2"),
    ("-fno-strict-aliasing", "-fno-strict-aliasing", ""),
    ("-fno-schedule-insns", "-fno-schedule-insns", ""),
    ("-fno-schedule-insns2", "-fno-schedule-insns2", ""),
    ("-fno-strength-reduce", "-fno-strength-reduce", ""),
    ("-funroll-loops", "-funroll-loops", ""),
    ("-fno-gcse", "-fno-gcse", ""),
    ("-fno-rerun-cse-after-loop", "-fno-rerun-cse-after-loop", ""),
    ("-fno-rerun-loop-opt", "-fno-rerun-loop-opt", ""),
    ("-fno-expensive-optimizations", "-fno-expensive-optimizations", ""),
    ("-fno-caller-saves", "-fno-caller-saves", ""),
    ("-fno-peephole", "-fno-peephole", ""),
    ("-fno-defer-pop", "-fno-defer-pop", ""),
    ("-fforce-mem", "-fforce-mem", ""),
    ("-fforce-addr", "-fforce-addr", ""),
    ("-fno-cse-follow-jumps", "-fno-cse-follow-jumps", ""),
    ("-fcse-skip-blocks", "-fcse-skip-blocks", ""),
    ("-fno-thread-jumps", "-fno-thread-jumps", ""),
    ("-fno-inline", "-fno-inline", ""),
    ("-finline-functions", "-finline-functions", ""),
    ("-fno-exceptions", "-fno-exceptions", ""),
    ("-fno-rtti", "-fno-rtti", ""),
    ("-fno-builtin", "-fno-builtin", ""),
    ("-ffloat-store", "-ffloat-store", ""),
    ("-fno-common", "-fno-common", ""),
    ("-fno-fast-math", "", "-ffast-math"),
    ("-G0", "-G0", "-G8"),
]


def draft_files() -> list[Path]:
    return sorted(p for p in (ROOT / "src").rglob("*.cpp")
                  if re.search(r"^\s*#\s*ifdef\s+NONMATCHING", p.read_text(errors="replace"), re.M))


def listed() -> set:
    out = set()
    for line in (ROOT / "config" / "decompiled.txt").read_text().splitlines():
        parts = line.split()
        if parts and not parts[0].startswith("#"):
            out.add(parts[0])
    return out


def flags_for(add: str, remove: str) -> str:
    base = [f for f in shlex.split(DEFAULT_CFLAGS) if f not in shlex.split(remove)]
    return " ".join(base + shlex.split(add))


def run_one(src: Path, label: str, cflags: str) -> dict:
    """{pretty: (score, total, mangled-or-None)} for every function of src under cflags."""
    vid = re.sub(r"\W", "_", label)[:40] or "base"
    text = src.read_text(errors="replace")
    text = re.sub(r'#include "([^"]+)"', lambda m: f'#include "{(src.parent / m.group(1)).resolve()}"', text)
    WORK.mkdir(parents=True, exist_ok=True)
    copy = WORK / f"{src.stem}__{vid}.cpp"
    copy.write_text(text)
    env = dict(os.environ, EE_CFLAGS=cflags, EE_FLAGS_FOR=str(src))  # plus the file's config/cflags.txt flags
    try:
        r = subprocess.run([PY, "tools/match.py", str(copy)], cwd=ROOT, env=env,
                           capture_output=True, text=True, timeout=900)
    finally:
        copy.unlink(missing_ok=True)
        subprocess.run(["rm", "-rf", str(ROOT / "build" / "match" / copy.stem)])
        for suffix in (".elf", ".ld", ".syms.ld"):
            (ROOT / "build" / "match" / f"{copy.stem}{suffix}").unlink(missing_ok=True)
    if r.returncode != 0:
        return {"__error__": r.stderr[-300:]}
    out = {}
    for line in r.stdout.splitlines():
        if line.startswith("OK "):
            out[line[3:]] = (1, 1)
        else:
            m = re.match(r"^-- (.*?): \d+/\d+ instructions identical.*aligned (\d+)/(\d+)", line)
            if m:
                out[m.group(1)] = (int(m.group(2)), int(m.group(3)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="*")
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--flags", help="only these variants, ';'-separated flag sets added to the defaults")
    a = ap.parse_args()
    files = [Path(f).resolve() for f in a.files] or draft_files()
    variants = [(v, v, "") for v in a.flags.split(";")] if a.flags else VARIANTS
    jobs = [("base", DEFAULT_CFLAGS)] + [(lbl, flags_for(add, rem)) for lbl, add, rem in variants]
    print(f"{len(files)} files x {len(jobs)} flag sets (base: {DEFAULT_CFLAGS})", flush=True)

    # function name -> listed?  (pretty names come back from match.py; map through the demangler)
    from gcc2_demangle import demangle
    listed_pretty = set()
    for name in listed():
        try:
            listed_pretty.add(demangle(name).pretty)
        except Exception:
            pass

    results = {}
    with ThreadPoolExecutor(a.j) as pool:
        futs = {pool.submit(run_one, f, lbl, fl): (lbl, f) for lbl, fl in jobs for f in files}
        for fut in futs:
            lbl, f = futs[fut]
            results.setdefault(lbl, {})[str(f.relative_to(ROOT))] = fut.result()

    base = results["base"]
    report = []
    for lbl, _ in jobs[1:]:
        fixed, better, worse, broken, errors = [], [], [], [], []
        for f, funcs in results[lbl].items():
            if "__error__" in funcs:
                errors.append(f)
                continue
            for pretty, (s, t) in funcs.items():
                b = base.get(f, {}).get(pretty)
                if not b or "__error__" in base.get(f, {}):
                    continue
                bs, bt = b
                was_ok, now_ok = bs == bt == 1, s == t == 1
                if pretty in listed_pretty:
                    if was_ok and not now_ok:
                        broken.append(pretty)
                    continue
                if now_ok and not was_ok:
                    fixed.append(pretty)
                elif not now_ok and not was_ok:
                    d = s / max(t, 1) - bs / max(bt, 1)
                    if d > 0.001:
                        better.append((pretty, round(d, 3)))
                    elif d < -0.001:
                        worse.append((pretty, round(d, 3)))
                elif was_ok and not now_ok:
                    worse.append((pretty, -1))
        report.append({"flags": lbl, "fixed": fixed, "better": better, "worse": worse, "broken": broken,
                       "compile_errors": errors})
    report.sort(key=lambda r: (len(r["fixed"]) * 10 + len(r["better"]) - len(r["worse"]) - len(r["broken"]) * 5),
                reverse=True)
    (ROOT / "build" / "flag_audit.json").write_text(json.dumps(report, indent=1))
    print(f"{'flags':32s} fixed better worse broken errors")
    for r in report:
        print(f"{r['flags']:32s} {len(r['fixed']):5d} {len(r['better']):6d} {len(r['worse']):5d} "
              f"{len(r['broken']):6d} {len(r['compile_errors']):6d}"
              + (f"   fixed: {', '.join(r['fixed'][:4])}" if r["fixed"] else ""))


if __name__ == "__main__":
    main()
