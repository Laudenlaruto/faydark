#!/usr/bin/env python3
"""Check each upstream reference with Faydark's own toolchain, and cache a verdict.

    .venv/bin/python tools/upstream_verify.py build/upstream [--minutes 5]

For every upstream-matched candidate (tools/upstream_candidates.py), the upstream
C file is compiled as it is (its func_/D_ addresses renamed to the retail symbols,
its globals made extern) by tools/match.py, with the game's flags, and compared
with retail. Nothing is written to src/: the test files live in
build/upstream-verify/, the verdicts in build/upstream-verify/verdicts.json, keyed
by the hash of the upstream file, so each one is checked once.

Verdicts (read by tools/upstream_candidates.py to rank the agent's candidates):
  exact        compiles to retail's bytes and passes the fake-match checks: the
               reference is a faithful translation target
  exact-trick  matches only with tricks (fake-match constructs, or fewer parameters
               than the mangled signature): the logic is right, the shape is not
  near n/m     same compiler, n of m instructions aligned
  no-compile   the reference does not compile as is (first error kept)
  skipped      no definition to test (name not expressible in C, ...)

Upstream code is third-party data and a reference only: this never copies it into
the source tree.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402
import upstream_candidates  # noqa: E402

OUT = ROOT / "build" / "upstream-verify"
VERDICTS = OUT / "verdicts.json"
VERSION = 2  # bump when the transformation or the classification changes

PRELUDE = """typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
typedef float f32; typedef double f64;
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void *)0)
#endif
"""
C_NAME = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
GLOBAL_DEF = re.compile(
    r"(?m)^((?:volatile |const |static )*(?:[su](?:8|16|32|64)|f32|f64|int|char|float|short|void \*)"
    r"[\w\s\*]*\bD_[0-9A-F]{8}(?:\[[^\]]*\])?)\s*;")


def symbol_names() -> dict[str, str]:
    names = {}
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text().splitlines():
        m = re.match(r"(\S+) = 0x([0-9A-Fa-f]{8});", line)
        if m:
            names.setdefault(m.group(2).upper(), m.group(1))
    return names


def translate(text: str, names: dict[str, str]) -> str:
    text = re.sub(r'(?m)^#include "[^"]*"\n', "", text)
    text = GLOBAL_DEF.sub(r"extern \1;", text)

    def rename(m):
        name = names.get(m.group(2).upper())
        return name if name and C_NAME.match(name) else m.group(0)
    return PRELUDE + re.sub(r"\b(func|D)_([0-9A-Fa-f]{8})\b", rename, text)


def param_count(text: str, name: str) -> int | None:
    m = re.search(rf"\b{re.escape(name)}\s*\(([^)]*)\)\s*\{{", text)
    if not m:
        return None
    params = m.group(1).strip()
    return 0 if params in ("", "void") else params.count(",") + 1


def check(row: dict, names: dict[str, str]) -> dict:
    """As C first; a file that doesn't compile as C is tried as C++ (upstream writes some files in C++:
    struct tags used as types, classes), inside extern "C" so the retail names are not mangled again."""
    name = row["name"]
    source = Path(row["source"])
    source = source if source.is_absolute() else ROOT / source
    text = translate(source.read_text(errors="replace"), names)
    if not re.search(rf"\b{re.escape(name)}\s*\(", text):
        return {"verdict": "skipped", "detail": "no definition under the retail name"}
    for old in OUT.glob(f"u{row['addr']:08X}.c*"):
        old.unlink()
    v = check_file(OUT / f"u{row['addr']:08X}.c", text, name)
    if v["verdict"] == "no-compile":
        head, _, body = text.partition("#endif\n")  # after the prelude
        cxx = check_file(OUT / f"u{row['addr']:08X}.cpp", head + "#endif\nextern \"C\" {\n" + body + "\n}\n", name)
        if cxx["verdict"] != "no-compile":
            (OUT / f"u{row['addr']:08X}.c").unlink(missing_ok=True)
            return {**cxx, "lang": "c++"}
        (OUT / f"u{row['addr']:08X}.cpp").unlink(missing_ok=True)
    return v


def check_file(test: Path, text: str, name: str) -> dict:
    test.write_text(text)
    p = subprocess.run([sys.executable, "tools/match.py", str(test), "--json"],
                       cwd=ROOT, capture_output=True, text=True, timeout=600)
    m = re.search(r"^MATCH_JSON (.*)$", p.stdout, re.M)
    result = json.loads(m.group(1)).get(name) if m else None
    if result is True:
        tricks = []
        fake = subprocess.run([sys.executable, "tools/fakematch.py", str(test)],
                              cwd=ROOT, capture_output=True, text=True)
        if fake.returncode:
            tricks += [l.split(": ", 1)[-1] for l in fake.stdout.splitlines() if l.strip()][:2]
        d = demangle(name)
        want = None
        if d.kind != "c":  # static methods can't be told apart: counted with `this`, rarely wrong
            want = len([a for a in d.args if a != "..."]) + (d.kind in ("method", "ctor", "dtor", "operator"))
        got = param_count(text, name)
        if want is not None and got is not None and got < want:
            tricks.append(f"{got} parameters for {want}")
        if tricks:
            return {"verdict": "exact-trick", "detail": "; ".join(tricks)}
        return {"verdict": "exact"}
    if m and result is None and p.returncode == 0:
        return {"verdict": "skipped", "detail": "the function was not compiled"}
    aligned = re.search(rf"{re.escape(demangle(name).pretty)}.*?aligned (\d+)/(\d+)", p.stdout)
    if aligned:
        return {"verdict": "near", "detail": f"{aligned.group(1)}/{aligned.group(2)}"}
    errors = [l for l in (p.stdout + p.stderr).splitlines()
              if re.search(r":\d+: (?!warning)", l) or "error" in l.lower()]
    return {"verdict": "no-compile", "detail": (errors[0].split(": ", 1)[-1] if errors else "")[:160]}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("upstream", type=Path)
    parser.add_argument("--minutes", type=float, default=0, help="stop after this long (0: check everything)")
    args = parser.parse_args()
    upstream = args.upstream.resolve()
    metadata = json.loads((upstream / "decompdecomp.json").read_text())
    symbol_map = json.loads((ROOT / "build" / "symbol_map.json").read_text())
    completed = {f[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
                 if (f := l.split()) and not f[0].startswith("#")}
    rows, _ = upstream_candidates.candidate_rows(upstream, metadata["functions"], symbol_map, completed, 10**9)
    OUT.mkdir(parents=True, exist_ok=True)
    verdicts = json.loads(VERDICTS.read_text()) if VERDICTS.is_file() else {}
    names = symbol_names()
    deadline = time.time() + args.minutes * 60 if args.minutes else None
    checked = 0
    for row in rows:
        if deadline and time.time() > deadline:
            break
        source = Path(row["source"])
        source = source if source.is_absolute() else ROOT / source
        key = f"{VERSION}:{hashlib.sha1(source.read_bytes()).hexdigest()}"
        if verdicts.get(row["name"], {}).get("key") == key:
            continue
        try:
            v = check(row, names)
        except subprocess.TimeoutExpired:
            v = {"verdict": "no-compile", "detail": "timeout"}
        verdicts[row["name"]] = {**v, "key": key, "addr": f"0x{row['addr']:08X}"}
        checked += 1
        print(f"{row['name']}: {v['verdict']} {v.get('detail', '')}", flush=True)
        if checked % 20 == 0:
            VERDICTS.write_text(json.dumps(verdicts, indent=1, sort_keys=True))
    VERDICTS.write_text(json.dumps(verdicts, indent=1, sort_keys=True))
    counts = {}
    for row in rows:
        v = verdicts.get(row["name"], {}).get("verdict", "unchecked")
        counts[v] = counts.get(v, 0) + 1
    print(f"checked {checked}; candidates by verdict: {counts}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
