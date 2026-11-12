#!/usr/bin/env python3
"""Per-global volatile audit: which globals, declared `volatile` in a file, fix its drafts without breaking
anything already matched?

    tools/volatile_audit.py [-j 12] [files...]     (default: every src/main file with drafts)

Evidence for config/volatile_globals.txt (see docs/decompiling.md, "volatile"): a global that the original
declared volatile fixes or improves drafts and breaks nothing when declared so in every file that uses it.
One that breaks a matched function was not volatile. A good result is not enough on its own: the global must
also be shared with an interrupt handler or another thread (literal-pool constants, D_0047F..., never are).

For each file with NONMATCHING drafts, and each global it declares `extern` (not a function), the file is
compiled (tools/match.py) with every extern declaration of that global made volatile, and compared with the
file as it is. Also one variant per file with `volatile` on casts to hardware addresses (0x10000000..0x12FFFFFF).
Files are edited in place one variant at a time (restored after), several files in parallel.
Results: build/volatile_audit.json and a summary on stdout.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PY = str(ROOT / ".venv" / "bin" / "python")
EXTERN = re.compile(r"^(extern\s+(?!\"C\")(?:const\s+)?)([\w:<> ]+?)(\s*[*&\s]+\s*|\s+)(\w+)(\s*(?:\[[^\]]*\])*)\s*;", re.M)
HW_CAST = re.compile(r"\*\s*\(\s*((?:unsigned\s+|signed\s+)?(?:long long|long|int|short|char|float|u_int|u_long|u_short|u_char))\s*\*\s*\)\s*(0x1[0-2][0-9A-Fa-f]{6})")


def scores(path: Path) -> dict[str, tuple[bool, float]]:
    out = subprocess.run([PY, "tools/match.py", str(path)], capture_output=True, text=True, cwd=ROOT).stdout
    res = {}
    for line in out.splitlines():
        m = re.match(r"^OK (.+)$", line)
        if m:
            res[m.group(1)] = (True, 1.0)
            continue
        m = re.match(r"^-- (.+?): .*aligned (\d+)/(\d+)", line)
        if m:
            res[m.group(1)] = (False, int(m.group(2)) / max(1, int(m.group(3))))
    return res


def variants(text: str):
    names = {}
    for m in EXTERN.finditer(text):
        if "(" in m.group(0) or "volatile" in m.group(0):
            continue
        names.setdefault(m.group(4), True)
    for name in names:
        def edit(m, name=name):
            if m.group(4) != name or "(" in m.group(0) or "volatile" in m.group(0):
                return m.group(0)
            pre, typ, sep, n, arr = m.groups()
            if "*" in sep and not arr:
                return f"{pre}{typ}{sep.rstrip()}volatile {n}{arr};"     # T *volatile p
            return f"{pre}volatile {typ}{sep}{n}{arr};"                  # volatile T x / x[N]
        new = EXTERN.sub(edit, text)
        if new != text:
            yield name, new
    hw = HW_CAST.sub(lambda m: f"*(volatile {m.group(1)} *){m.group(2)}", text)
    if hw != text:
        yield "<hardware casts>", hw


def compare(base, got, path, name):
    fixed = [f for f, (ok, _) in got.items() if ok and f in base and not base[f][0]]
    broken = [f for f, (ok, _) in base.items() if ok and not got.get(f, (False, 0))[0]]
    better = [f for f, (ok, s) in got.items() if not ok and f in base and s > base[f][1] + 1e-9]
    worse = [f for f, (ok, s) in got.items() if not ok and f in base and not base[f][0] and s < base[f][1] - 1e-9]
    return {"file": str(path), "global": name, "fixed": fixed, "broken": broken,
            "better": better, "worse": worse, "compiled": bool(got)}


def audit_file(path: Path) -> list[dict]:
    orig = path.read_text()
    base = scores(path)
    results = []
    try:
        texts = dict(variants(orig))
        for name, text in texts.items():
            path.write_text(text)
            got = scores(path)
            r = compare(base, got, path, name)
            results.append(r)
            fixed, broken, better, worse = r["fixed"], r["broken"], r["better"], r["worse"]
            print(f"{path.name}: {name}: fixed {len(fixed)} broken {len(broken)} better {len(better)} worse {len(worse)}"
                  f"{'' if got else ' (compile error)'}", flush=True)
        # all the globals that helped (fixed or improved a draft) and broke nothing, together
        helpful = [r["global"] for r in results if r["compiled"] and not r["broken"] and (r["fixed"] or r["better"])]
        if len(helpful) > 1:
            text = orig
            for name in helpful:
                text = dict(variants(text)).get(name, text)
            path.write_text(text)
            got = scores(path)
            r = compare(base, got, path, "+".join(helpful))
            results.append(r)
            print(f"{path.name}: COMBINED {r['global']}: fixed {len(r['fixed'])} broken {len(r['broken'])}", flush=True)
    finally:
        path.write_text(orig)
    return results


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-j", type=int, default=12)
    ap.add_argument("files", nargs="*")
    a = ap.parse_args()
    files = [Path(f) for f in a.files] or sorted(p for p in (ROOT / "src" / "main").glob("*.cpp")
                                                if "#ifdef NONMATCHING" in p.read_text(errors="replace"))
    with ThreadPoolExecutor(a.j) as pool:
        allres = [r for rs in pool.map(audit_file, files) for r in rs]
    (ROOT / "build" / "volatile_audit.json").write_text(json.dumps(allres, indent=1))
    good = [r for r in allres if r["fixed"] and not r["broken"]]
    print(f"\n{len(allres)} variants in {len(files)} files; {len(good)} fix drafts and break nothing:")
    for r in sorted(good, key=lambda r: -len(r["fixed"])):
        print(f"  {Path(r['file']).name}: {r['global']}: fixes {', '.join(r['fixed'])}"
              + (f"; better {len(r['better'])}" if r["better"] else "") + (f"; worse {len(r['worse'])}" if r["worse"] else ""))


if __name__ == "__main__":
    main()
