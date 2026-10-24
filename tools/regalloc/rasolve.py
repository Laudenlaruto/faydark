#!/usr/bin/env python3
"""Find the register allocation retail had, by steering the real compiler.

    .venv/bin/python tools/regalloc/rasolve.py <src file> <mangled> [-j 6] [--depth 3] [--beam 4]

For a draft whose instructions are right but whose registers aren't, this asks
the real ee-gcc (under gdb, tools/regalloc/ra_hooks.py) which allocation order
reproduces retail: it tries "allocate pseudo X first / last" in the global and
local allocators, keeps the knob sets that raise the aligned score, and combines
them (beam search). The answer is reported in C terms: which variables must end
up in which registers, and which priority change got them there. That tells you
what to change in the source (declaration order, uses, loop shape, a temporary),
which is the part only a person or the agent can do; the knobs themselves are
never part of the build.

Writes build/regalloc/<mangled>.json.
"""

from __future__ import annotations

import argparse
import itertools
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
PY = str(ROOT / ".venv" / "bin" / "python")
OUT = ROOT / "build" / "regalloc"


class Evaluator:
    """Compiles a private copy of the source with knobs and scores the function."""

    def __init__(self, src: Path, mangled: str, workers: int):
        self.src, self.mangled = src, mangled
        text = src.read_text(errors="replace")
        self.text = re.sub(r'#include "([^"]+)"', lambda m: f'#include "{(src.parent / m.group(1)).resolve()}"', text)
        self.work = OUT / "work"
        self.work.mkdir(parents=True, exist_ok=True)
        self.slots = list(range(workers))
        self.cache = {}

    def run(self, knobs: dict, slot: int, dump: bool = False):
        key = json.dumps(knobs, sort_keys=True)
        if key in self.cache and not dump:
            return self.cache[key]
        stem = f"{self.src.stem}__ra{slot}"
        path = self.work / f"{stem}.cpp"
        path.write_text(self.text)
        cfg = self.work / f"{stem}.json"
        dump_path = self.work / f"{stem}.dump.json"
        cfg.write_text(json.dumps({"function": self.mangled, "dump": str(dump_path) if dump else None, **knobs}))
        env = dict(os.environ, FAYDARK_RA=str(cfg), EE_FLAGS_FOR=str(self.src.resolve()))
        r = subprocess.run([PY, "tools/match.py", str(path), self.mangled], cwd=ROOT, env=env,
                           capture_output=True, text=True)
        if re.search(r"^OK ", r.stdout, re.M):
            score = (1, 1)
        else:
            m = re.search(r"aligned (\d+)/(\d+)", r.stdout)
            score = (int(m.group(1)), int(m.group(2))) if m else (0, 1)
        self.cache[key] = score
        if dump:
            return score, json.loads(dump_path.read_text()) if dump_path.exists() else {}
        return score

    def run_many(self, knob_sets: list[dict]):
        with ThreadPoolExecutor(len(self.slots)) as pool:
            return list(pool.map(lambda kv: self.run(kv[1], kv[0] % len(self.slots)), enumerate(knob_sets)))


def ratio(s):
    return s[0] / s[1]


def merge(a: dict, b: dict) -> dict | None:
    """Combine two knob sets; None when they conflict (same pseudo moved both ways)."""
    out = {k: list(v) for k, v in a.items()}
    for k, v in b.items():
        for r in v:
            other = k.replace("first", "last") if "first" in k else k.replace("last", "first")
            if r in out.get(other, []):
                return None
            if r not in out.setdefault(k, []):
                out[k].append(r)
    return out


def describe(knobs: dict, dump: dict) -> list[str]:
    names = dump.get("vars", {})
    order = [g["reg"] for g in dump.get("global", [])]
    lines = []
    for k, regs in knobs.items():
        for r in regs:
            who = f"`{names[str(r)]}`" if str(r) in names else f"pseudo {r} (a temporary)"
            where = f", now {order.index(r) + 1} of {len(order)}" if k.startswith("global") and r in order else ""
            lines.append(f"{k.split('_')[0]} allocation: {who} {'first' if k.endswith('first') else 'last'}{where}")
    return lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("mangled")
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--depth", type=int, default=3)
    ap.add_argument("--beam", type=int, default=4)
    a = ap.parse_args()
    src = Path(a.src)
    ev = Evaluator(src, a.mangled, a.j)

    base, dump = ev.run({}, 0, dump=True)
    if not dump.get("seen"):
        sys.exit(f"the hooks never saw {a.mangled} (no global allocation, or wrong name)")
    print(f"baseline: aligned {base[0]}/{base[1]}", flush=True)
    if base == (1, 1):
        print("already matches")
        return
    # global allocation only places the pseudos local allocation left unassigned; the
    # allocno table lists more (for conflicts), so every assigned pseudo is a local candidate
    global_regs = [g["reg"] for g in dump["global"]]
    local_regs = sorted(int(r) for r in dump["assignment"])
    singles = ([{"global_first": [r]} for r in global_regs] + [{"global_last": [r]} for r in global_regs]
               + [{"local_first": [r]} for r in local_regs] + [{"local_last": [r]} for r in local_regs])
    print(f"{len(global_regs)} global and {len(local_regs)} local pseudos: {len(singles)} single moves", flush=True)

    scored = list(zip(ev.run_many(singles), singles))
    good = sorted([(s, k) for s, k in scored if ratio(s) > ratio(base)], key=lambda x: -ratio(x[0]))
    best = max(scored, key=lambda x: ratio(x[0]), default=(base, {}))
    if ratio(best[0]) <= ratio(base):
        best = (base, {})
    print(f"singles: {len(good)} improve; best {best[0][0]}/{best[0][1]}", flush=True)

    beam = good[:a.beam]
    for depth in range(2, a.depth + 1):
        if best[0] == (1, 1) or not beam:
            break
        cands = []
        for (_, k1), (_, k2) in itertools.product(beam, good[:max(a.beam * 3, 8)]):
            m = merge(k1, k2)
            if m and m != k1 and m not in cands:
                cands.append(m)
        results = list(zip(ev.run_many(cands), cands))
        results.sort(key=lambda x: -ratio(x[0]))
        if results and ratio(results[0][0]) > ratio(best[0]):
            best = results[0]
        beam = [x for x in results if ratio(x[0]) > ratio(beam[-1][0]) * 0.999][:a.beam] or beam
        print(f"depth {depth}: {len(cands)} combinations, best {best[0][0]}/{best[0][1]}", flush=True)

    score, knobs = best
    _, after = ev.run(knobs, 0, dump=True) if knobs else (score, dump)
    names = dump.get("vars", {})
    moved = []
    for r, hard in sorted(after.get("assignment", {}).items(), key=lambda x: int(x[0])):
        before = dump["assignment"].get(r)
        if before != hard:
            moved.append(f"{'`' + names[r] + '`' if r in names else 'pseudo ' + r}: {before} -> {hard}")
    result = {"function": a.mangled, "src": str(src), "baseline": f"{base[0]}/{base[1]}",
              "best": f"{score[0]}/{score[1]}", "match": score == (1, 1), "knobs": knobs,
              "explanation": describe(knobs, dump), "register_changes": moved}
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / f"{re.sub(r'[^\w.]', '_', a.mangled)[:120]}.json").write_text(json.dumps(result, indent=1))
    print(json.dumps(result, indent=1))


if __name__ == "__main__":
    main()
