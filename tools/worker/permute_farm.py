#!/usr/bin/env python3
"""Permuter farm: keep decomp-permuter busy on near-miss drafts while the agent
waits for its quota, and triage what it finds.

    .venv/bin/python tools/worker/permute_farm.py [--budget 50] [--per-function 10] [-j 16]

Near misses (same size, mostly register allocation and statement order) are what
the permuter is for, and what an agent wastes compiles on. Each round:

  1. scores every NONMATCHING draft (tools/match.py, aligned similarity) and ranks
     them: same size as retail first, then by aligned score (>= 80%);
  2. skips drafts tried before unless their source changed (or 7 days passed);
  3. runs tools/permute.py on each (--per-function minutes) until --budget minutes
     are used or the agent starts a run;
  4. reduces the best result with tools/minimize_perm.py: an exact match becomes
     `clean` (plain code, ready to apply) or `fake` / `permissive` (needs a trick:
     record a FAKEMATCH note); a closer non-match becomes `improved-clean` (apply it:
     the draft gets closer) or `improved-fake` / `no_gain`.

Results: build/permute-farm/results.json; clean bodies in build/permute-farm/clean/.
The agent applies them at the start of its runs (tools/worker/agent-prompt.md).
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from gcc2_demangle import demangle  # noqa: E402

PY = str(ROOT / ".venv" / "bin" / "python")
FARM = ROOT / "build" / "permute-farm"
RESULTS = FARM / "results.json"
AGENT_LOCK = ROOT / "build" / ".agent.lock"
RETRY_AFTER = 7 * 86400


def agent_running() -> bool:
    # inside the worker container host pids aren't visible: the lock file is the signal
    # (agent-run.sh removes it on exit; the cron wrapper checks the pid before a round)
    return AGENT_LOCK.exists()


def draft_files():
    return sorted(p for p in (ROOT / "src").rglob("*.c*")
                  if re.search(r"^\s*#\s*ifdef\s+NONMATCHING", p.read_text(errors="replace"), re.M))


def function_text(src: Path, pretty: str) -> str:
    """The draft's source text (for change detection)."""
    qual = pretty.split("(")[0]
    text = src.read_text(errors="replace")
    m = re.search(rf"^[\w:*&<> \t]*\b{re.escape(qual)}\s*\([^;{{]*\)\s*\n?\{{", text, re.M)
    if not m:
        return ""
    return text[m.start():text.find("\n}\n", m.start()) + 3]


def is_fakematch(src: Path, pretty: str) -> bool:
    """The draft's comment already says only a trick matches it."""
    qual = pretty.split("(")[0]
    text = src.read_text(errors="replace")
    m = re.search(rf"^[\w:*&<> \t]*\b{re.escape(qual)}\s*\([^;{{]*\)\s*\n?\{{", text, re.M)
    if not m:
        return False
    block = text[text.rfind("#ifdef NONMATCHING", 0, m.start()):m.start()]
    return "FAKEMATCH" in block


def score_drafts():
    """[(src, mangled, pretty, aligned, total, same_size)] for every NONMATCHING draft."""
    out = []
    for src in draft_files():
        rel = src.relative_to(ROOT)
        r = subprocess.run([PY, "tools/match.py", str(rel)], cwd=ROOT, capture_output=True, text=True)
        index = {}
        idx = ROOT / "build" / "match" / src.stem / "index.json"
        if idx.exists():
            for name in json.loads(idx.read_text()):
                try:
                    index[demangle(name).pretty] = name
                except Exception:
                    pass
        for line in r.stdout.splitlines():
            m = re.match(r"^-- (.*?): \d+/\d+ instructions identical, size (0x[0-9a-f]+) vs (0x[0-9a-f]+), "
                         r"aligned (\d+)/(\d+)", line)
            if m and m.group(1) in index:
                out.append((rel, index[m.group(1)], m.group(1), int(m.group(4)), int(m.group(5)),
                            m.group(2) == m.group(3)))
    return out


def best_score(perm_dir: Path):
    best = None
    for s in perm_dir.glob("output-*/score.txt"):
        try:
            v = int(s.read_text().split()[0])
        except (ValueError, IndexError):
            continue
        best = v if best is None else min(best, v)
    return best


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--budget", type=float, default=50, help="minutes for this round")
    ap.add_argument("--per-function", type=float, default=10, help="permuter minutes per draft")
    ap.add_argument("-j", type=int, default=16)
    ap.add_argument("--min-aligned", type=float, default=0.80)
    a = ap.parse_args()
    deadline = time.time() + a.budget * 60

    FARM.mkdir(parents=True, exist_ok=True)
    (FARM / "clean").mkdir(exist_ok=True)
    results = json.loads(RESULTS.read_text()) if RESULTS.exists() else {}

    matched = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
               if l.split() and not l.startswith("#")}
    drafts = [d for d in score_drafts() if d[1] not in matched]  # stale drafts of matched functions
    ranked = sorted((d for d in drafts if d[3] / max(d[4], 1) >= a.min_aligned),
                    key=lambda d: (not d[5], -d[3] / max(d[4], 1)))
    print(f"{len(drafts)} drafts, {len(ranked)} near misses (>= {a.min_aligned:.0%} aligned)", flush=True)

    for src, mangled, pretty, al, tot, same in ranked:
        if time.time() > deadline - a.per_function * 60:
            print("budget used", flush=True)
            break
        if agent_running():
            print("agent started a run: stopping", flush=True)
            break
        h = hashlib.sha1(function_text(ROOT / src, pretty).encode()).hexdigest()[:12]
        prev = results.get(mangled, {})
        if prev.get("hash") == h and time.time() - prev.get("last_run", 0) < RETRY_AFTER:
            continue
        if is_fakematch(ROOT / src, pretty):
            continue
        print(f"permuting {pretty} ({al}/{tot} aligned, {'same size' if same else 'size differs'})", flush=True)
        perm = ROOT / "build" / "permute" / mangled
        subprocess.run(["rm", "-rf", str(perm)])
        r = subprocess.run(["timeout", str(int(a.per_function * 60)), PY, "tools/permute.py", str(src), mangled,
                            f"-j{a.j}", "--stop-on-zero"], cwd=ROOT, capture_output=True, text=True)
        entry = {"src": str(src), "pretty": pretty, "aligned": f"{al}/{tot}", "same_size": same, "hash": h,
                 "last_run": time.time(), "best_score": best_score(perm), "status": "none"}
        log = (r.stdout + r.stderr).replace("\r", "\n")
        base = re.search(r"base score = (\d+)", log)
        entry["base_score"] = int(base.group(1)) if base else None
        if not base:  # the permuter never got going (individual candidates may fail: that's normal)
            entry["status"] = "setup_failed"
            entry["detail"] = next((l for l in log.splitlines() if re.search(r"error|Unable|Syntax|not found", l, re.I)),
                                   log[-300:])[:300]
        elif entry["best_score"] is None or entry["best_score"] >= entry["base_score"]:
            entry["status"] = "no_gain"
        elif entry["best_score"] is not None:
            m = subprocess.run([PY, "tools/minimize_perm.py", str(src), mangled], cwd=ROOT,
                               capture_output=True, text=True)
            info = json.loads((perm / "MINIMAL.json").read_text()) if (perm / "MINIMAL.json").exists() else {}
            entry["status"] = info.get("status", "minimize_failed")
            entry["diff"] = info.get("diff", "")
            entry["fake_constructs"] = info.get("fake_constructs", [])
            if entry["status"] in ("clean", "improved-clean"):
                (FARM / "clean" / f"{re.sub(r'[^\w.]', '_', mangled)[:120]}.cpp").write_text(
                    f"// {pretty} [{mangled}] in {src}: permuter match reduced to its minimal change\n"
                    f"// diff against the draft:\n" + "".join(f"// {l}\n" for l in entry["diff"].splitlines())
                    + "\n" + (perm / "MINIMAL.cpp").read_text())
        if entry["status"] == "setup_failed":
            entry.pop("hash")  # a tooling problem, not a verdict: retry next round
        print(f"  -> {entry['status']} (best score {entry['best_score']})", flush=True)
        results[mangled] = entry
        RESULTS.write_text(json.dumps(results, indent=1))


if __name__ == "__main__":
    main()
