#!/usr/bin/env python3
"""Rewrite literal-pool constants (extern D_ symbols in .lit4/.lit8) as literals in NONMATCHING drafts and see
which drafts then match.

    tools/lit_convert.py [-j 12] [--apply] [--only only.json] [files...]

Background (docs/decompiling.md, "Float constants are literals"): a float the original wrote as a literal is
loaded by GCC at its use, but declared as `extern const float D_0047F...` it is a variable whose load GCC may
hoist or share. This finds the drafts where the literal spelling helps. With --apply the conversions stay; a
folded constant (1 / 0.68f from `/ (1.0f - 0.32f)`) is not recovered, write those by hand. Comments are also
rewritten: check the diff.

Per file: every draft block's D_ literal-pool symbols are replaced by the literal with the same bits (the shortest
decimal that rounds to them: 0.32f, 1e-05f, 0.5 for a double), the file is matched (tools/match.py) and compared
with the original. Without --apply the file is restored. Results: build/lit_convert.json.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
PY = str(ROOT / ".venv" / "bin" / "python")
D = re.compile(r"\bD_([0-9A-F]{8})\b")


def gcc_spelling(raw: bytes, fmt: str) -> str | None:
    """The shortest decimal that GCC 2.96 turns into these bits. Its decimal-to-float conversion truncates (toward
    zero) instead of rounding: `1.7f` gives 0x3FD99999 (1.69999993), not the nearest float 0x3FD9999A. So the
    spelling must lie in [value, next float away from zero)."""
    from decimal import Decimal, ROUND_FLOOR, ROUND_CEILING, getcontext
    from fractions import Fraction
    getcontext().prec = 60
    v = struct.unpack(fmt, raw)[0]
    if v == 0:
        return "0.0"
    size = len(raw)
    bits = int.from_bytes(raw, "little")
    nxt = struct.unpack(fmt, (bits + 1).to_bytes(size, "little"))[0]     # next magnitude away from zero
    lo, hi = sorted((Fraction(v), Fraction(nxt)))
    lo_ok = lambda x: lo <= x < hi if v > 0 else lo < x <= hi            # noqa: E731
    exact = Decimal(Fraction(v).numerator) / Decimal(Fraction(v).denominator)
    for p in range(1, 18):
        for rounding in ((ROUND_CEILING, ROUND_FLOOR) if v > 0 else (ROUND_FLOOR, ROUND_CEILING)):
            q = exact.adjusted() - p + 1
            d = exact.quantize(Decimal(1).scaleb(q), rounding=rounding)
            if lo_ok(Fraction(d)):
                s = f"{d.normalize():g}" if abs(d.adjusted()) < 15 else f"{d.normalize():E}".lower()
                return s
    return None


def literal_table():
    e = ELFFile(open(ROOT / "iso" / "SLUS_205.65", "rb"))
    table = {}
    for name, size, fmt in ((".lit4", 4, "<f"), (".lit8", 8, "<d")):
        s = e.get_section_by_name(name)
        if s is None:
            continue
        data, base = s.data(), s["sh_addr"]
        for off in range(0, len(data) - size + 1, size):
            raw = data[off:off + size]
            v = struct.unpack(fmt, raw)[0]
            if v != v or v in (float("inf"), float("-inf")):
                continue
            txt = gcc_spelling(raw, fmt)
            if txt is None:
                continue
            if "e" not in txt and "." not in txt:
                txt += ".0"
            lit = txt + ("f" if size == 4 else "")
            table[f"{base + off:08X}"] = f"({lit})" if lit.startswith("-") else lit
    return table


def scores(path: Path):
    out = subprocess.run([PY, "tools/match.py", str(path)], capture_output=True, text=True, cwd=ROOT).stdout
    res = {}
    for line in out.splitlines():
        if line.startswith("OK "):
            res[line[3:]] = (True, 1.0)
        m = re.match(r"^-- (.+?): .*aligned (\d+)/(\d+)", line)
        if m:
            res[m.group(1)] = (False, int(m.group(2)) / max(1, int(m.group(3))))
    return res


def convert(text: str, table: dict, only: list[str] | None = None) -> tuple[str, int]:
    n = 0
    def block(m):
        nonlocal n
        body = m.group(2)
        if only is not None and not any(re.search(rf"\b{re.escape(f)}\s*\(", body) for f in only):
            return m.group(0)
        def sub(s):
            nonlocal n
            addr = s.group(1)
            if addr not in table:
                return s.group(0)
            before, after = body[max(0, s.start() - 1):s.start()], body[s.end():s.end() + 1]
            if before == "&" or after == "[":
                return s.group(0)
            n += 1
            return table[addr]
        # leave the extern declarations alone (a literal can't be declared)
        lines = []
        for line in body.split("\n"):
            lines.append(line if re.match(r"\s*extern\b", line) else D.sub(sub, line))
        return m.group(1) + "\n".join(lines) + m.group(3)
    new = re.sub(r"(#ifdef NONMATCHING\n)(.*?)(#endif)", block, text, flags=re.S)
    return new, n


def run(path: Path, table: dict, apply: bool, only=None):
    orig = path.read_text()
    new, n = convert(orig, table, only)
    if n == 0:
        return None
    base = scores(path)
    try:
        path.write_text(new)
        got = scores(path)
    finally:
        if not apply:
            path.write_text(orig)
    fixed = [f for f, (ok, _) in got.items() if ok and f in base and not base[f][0]]
    broken = [f for f, (ok, _) in base.items() if ok and not got.get(f, (False, 0))[0]]
    better = [(f, round(base[f][1], 3), round(s, 3)) for f, (ok, s) in got.items()
              if not ok and f in base and not base[f][0] and s > base[f][1] + 1e-9]
    worse = [(f, round(base[f][1], 3), round(s, 3)) for f, (ok, s) in got.items()
             if not ok and f in base and not base[f][0] and s < base[f][1] - 1e-9]
    print(f"{path.name}: {n} replacements; fixed {len(fixed)} better {len(better)} worse {len(worse)} broken {len(broken)}"
          f"{'' if got else ' (compile error)'}", flush=True)
    return {"file": str(path), "replacements": n, "fixed": fixed, "better": better, "worse": worse,
            "broken": broken, "compiled": bool(got)}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-j", type=int, default=12)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--only", help="JSON {file: [function base names]}: convert only the blocks defining them")
    ap.add_argument("files", nargs="*")
    a = ap.parse_args()
    only = json.loads(Path(a.only).read_text()) if a.only else None
    table = literal_table()
    files = [Path(f) for f in a.files] or ([ROOT / f for f in only] if only else None) or sorted(p for p in (ROOT / "src").rglob("*.cpp")
                                                if "#ifdef NONMATCHING" in p.read_text(errors="replace"))
    with ThreadPoolExecutor(a.j) as pool:
        res = [r for r in pool.map(lambda p: run(p, table, a.apply, only.get(str(p.relative_to(ROOT))) if only else None), files) if r]
    (ROOT / "build" / "lit_convert.json").write_text(json.dumps(res, indent=1))
    print(f"\n{sum(len(r['fixed']) for r in res)} drafts fixed, {sum(len(r['better']) for r in res)} better, "
          f"{sum(len(r['worse']) for r in res)} worse, {sum(len(r['broken']) for r in res)} broken")
    for r in res:
        for f in r["fixed"]:
            print(f"  FIXED {Path(r['file']).name}: {f}")


if __name__ == "__main__":
    main()
