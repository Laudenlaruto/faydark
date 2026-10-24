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
  3b. for same-size drafts, first asks the real compiler whether register
     allocation alone explains the gap (tools/regalloc/rasolve.py): exact,
     partial or none, recorded with the variables involved;
  4. reduces the best result with tools/minimize_perm.py: an exact match becomes
     `clean` (plain code, ready to apply) or `fake` / `permissive` (needs a trick:
     record a FAKEMATCH note); a closer non-match becomes `improved-clean` (apply it:
     the draft gets closer) or `improved-fake` / `no_gain`.

Results: build/permute-farm/results.json; clean bodies in build/permute-farm/clean/.

A `clean` exact match is applied right away: the minimal function replaces the
draft, leaves `#ifdef NONMATCHING`, is listed in config/decompiled.txt, and is
committed only if the full build still matches retail (otherwise it is put back
and left for the agent, as are `improved-clean` results).

When every near miss was tried recently, a round takes the next tier: drafts
>= 60% aligned, with twice the time each. A round stops early when the agent
starts or could start (quota open), so the farm never delays it by more than
one function.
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


def agent_could_start() -> bool:
    """The agent's next cron tick would start a run: not paused, queue not empty,
    no recorded wait, quota gate open (tools/worker/quota_gate.py)."""
    if (ROOT / "build" / ".agent.pause").exists():
        return False
    try:
        if time.time() < int((ROOT / "build" / ".agent.limited-until").read_text().strip()):
            return False
    except (OSError, ValueError):
        pass
    if not re.search(r"^(todo|wip) ", (ROOT / "config" / "decomp_queue.txt").read_text(), re.M):
        return False
    r = subprocess.run([PY, "tools/worker/quota_gate.py", "build/agent-logs"], cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip() == "ok"


def tidy(lines: list[str]) -> str:
    """tools/minimize_perm.py's one-statement-per-line tokens back to readable C++."""
    out, depth = [], 0
    for l in lines:
        s = re.sub(r"\s*->\s*", "->", l)
        s = re.sub(r"\s+([,;)\]])", r"\1", s)
        s = re.sub(r"([(\[])\s+", r"\1", s)
        s = re.sub(r"(\w)\s+(\+\+|--)", r"\1\2", s)
        s = re.sub(r"(!|~)\s+", r"\1", s)
        s = re.sub(r"\s*::\s*", "::", s)
        s = re.sub(r"\b(\w+)\s+\(", lambda m: m.group(1) + (" (" if m.group(1) in ("if", "for", "while", "switch", "return") else "("), s)
        s = re.sub(r"\*\s+\)", "*)", s)
        s = re.sub(r"([\w)\]])\s+\[", r"\1[", s)          # a [i], f(x) [i]
        s = re.sub(r"\[(-|~|!)\s+", r"[\1", s)             # [- 1]
        s = re.sub(r"(=|\(|,|return)\s+-\s+(\d)", r"\1 -\2", s)  # = - 1
        if s.startswith("}"):
            depth = max(depth - 1, 0)
        out.append("    " * depth + s)
        if s.endswith("{"):
            depth += 1
    return "\n".join(out) + "\n"


def apply_match(src: Path, mangled: str, pretty: str, body: str, summary: str) -> str:
    """Put a clean exact match into the source, list it, verify the full build.
    Returns 'applied', or why it was left for the agent."""
    path = ROOT / src
    text = path.read_text()
    qual = pretty.split("(")[0]
    m = re.search(rf"^[\w:*&<> \t]*\b{re.escape(qual)}\s*\([^;{{]*\)\s*\n?\{{", text, re.M)
    if not m:
        return "definition not found"
    start = text.rfind("#ifdef NONMATCHING", 0, m.start())
    from minimize_perm import body_end
    end_def = body_end(text, m.end() - 1)
    endif = text.find("#endif", end_def)
    if start < 0 or endif < 0:
        return "not in a NONMATCHING block"
    head, tail = text[start:m.start()], text[end_def:endif]
    if any(l.strip() and not l.strip().startswith(("//", "#ifdef")) for l in head.splitlines()) or tail.strip():
        return "the NONMATCHING block holds more than this function"
    new_text = text[:start] + f"// Matched by the permuter farm ({summary}).\n" + body + text[endif + len("#endif"):]
    listing = ROOT / "config" / "decompiled.txt"
    old_listing = listing.read_text()
    path.write_text(new_text)
    listing.write_text(old_listing.rstrip("\n") + f"\n{mangled:<45} {src}\n")

    def undo(why):
        path.write_text(text)
        listing.write_text(old_listing)
        return why

    from fakematch import check_text
    if check_text(body):
        return undo("fake-match constructs in the result")
    r = subprocess.run(f"{PY} configure.py --split > build/configure.log 2>&1 && .venv/bin/ninja 2>&1 | tail -1",
                       shell=True, cwd=ROOT, capture_output=True, text=True)
    if not r.stdout.startswith("OK"):
        undo("the full build does not match with it")
        subprocess.run(f"{PY} configure.py --split > build/configure.log 2>&1", shell=True, cwd=ROOT)
        return "the full build does not match with it"
    subprocess.run(["git", "add", "src", "config"], cwd=ROOT)
    msg = (f"Decompile {pretty} (permuter farm)\n\nThe permuter's match reduced to its minimal change "
           f"(tools/minimize_perm.py), verified with the full build.\n\nCo-Authored-By: Claude <noreply@anthropic.com>")
    c = subprocess.run(["git", "commit", "-q", "-m", msg], cwd=ROOT, capture_output=True, text=True)
    return "applied" if c.returncode == 0 else "commit failed: " + c.stderr[-200:]


def regalloc_verdict(src: Path, mangled: str, aligned: int, total: int) -> dict:
    """Ask the real compiler (tools/regalloc/rasolve.py) whether register allocation
    alone explains the gap: exact (an allocation reproduces retail), partial (it
    closes part of it), none (the difference is elsewhere: order, structure)."""
    out = ROOT / "build" / "regalloc" / f"{re.sub(r'[^\w.]', '_', mangled)[:120]}.json"
    out.unlink(missing_ok=True)
    r = subprocess.run(["timeout", "900", PY, "tools/regalloc/rasolve.py", str(src), mangled, "-j", "8", "--depth", "2"],
                       cwd=ROOT, capture_output=True, text=True)
    if not out.exists():
        return {"verdict": "unknown", "detail": (r.stdout + r.stderr).strip().splitlines()[-1:][0][:200]
                if (r.stdout + r.stderr).strip() else "no result"}
    res = json.loads(out.read_text())
    b = [int(x) for x in res["best"].split("/")]
    verdict = "exact" if res["match"] else "partial" if b[0] * total > aligned * b[1] else "none"
    return {"verdict": verdict, "best": res["best"], "explanation": res["explanation"],
            "register_changes": res["register_changes"]}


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
    from minimize_perm import body_end
    return text[m.start():body_end(text, m.end() - 1)]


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
    ap.add_argument("--wide-aligned", type=float, default=0.60, help="second tier, once the near misses are done")
    ap.add_argument("--max-insns", type=int, default=400, help="larger drafts are left to hand work")
    a = ap.parse_args()
    deadline = time.time() + a.budget * 60

    FARM.mkdir(parents=True, exist_ok=True)
    (FARM / "clean").mkdir(exist_ok=True)
    results = json.loads(RESULTS.read_text()) if RESULTS.exists() else {}

    matched = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
               if l.split() and not l.startswith("#")}
    drafts = [d for d in score_drafts() if d[1] not in matched  # stale drafts of matched functions
              and d[4] <= a.max_insns]  # random search doesn't scale to the giants (item::getValue, 1432)
    def due(d):
        src, mangled, pretty = d[0], d[1], d[2]
        h = hashlib.sha1(function_text(ROOT / src, pretty).encode()).hexdigest()[:12]
        prev = results.get(mangled, {})
        recent = prev.get("hash") == h and time.time() - prev.get("last_run", 0) < RETRY_AFTER
        return not recent and not is_fakematch(ROOT / src, pretty)

    ratio = lambda d: d[3] / max(d[4], 1)  # noqa: E731
    order = lambda d: (not d[5], -ratio(d))  # noqa: E731
    ranked = sorted((d for d in drafts if ratio(d) >= a.min_aligned and due(d)), key=order)
    per_function = a.per_function
    if ranked:
        print(f"{len(drafts)} drafts, {len(ranked)} near misses due (>= {a.min_aligned:.0%} aligned)", flush=True)
    else:
        ranked = sorted((d for d in drafts if a.wide_aligned <= ratio(d) < a.min_aligned and due(d)), key=order)
        per_function = a.per_function * 2
        print(f"{len(drafts)} drafts, near misses all tried: second tier, {len(ranked)} drafts due "
              f"(>= {a.wide_aligned:.0%} aligned, {per_function:g} min each)", flush=True)

    for src, mangled, pretty, al, tot, same in ranked:
        if time.time() > deadline - per_function * 60:
            print("budget used", flush=True)
            break
        if agent_running() or agent_could_start():
            print("the agent is starting (or could): stopping", flush=True)
            break
        h = hashlib.sha1(function_text(ROOT / src, pretty).encode()).hexdigest()[:12]
        ra = None
        if same:  # same size: maybe only registers differ; ask the compiler first
            ra = regalloc_verdict(src, mangled, al, tot)
            print(f"registers {pretty}: {ra['verdict']}" + (f" ({ra.get('best')})" if ra.get("best") else ""), flush=True)
        print(f"permuting {pretty} ({al}/{tot} aligned, {'same size' if same else 'size differs'})", flush=True)
        perm = ROOT / "build" / "permute" / mangled
        subprocess.run(["rm", "-rf", str(perm)])
        r = subprocess.run(["timeout", str(int(per_function * 60)), PY, "tools/permute.py", str(src), mangled,
                            f"-j{a.j}", "--stop-on-zero"], cwd=ROOT, capture_output=True, text=True)
        entry = {"src": str(src), "pretty": pretty, "aligned": f"{al}/{tot}", "same_size": same, "hash": h,
                 "last_run": time.time(), "best_score": best_score(perm), "status": "none"}
        if ra:
            entry["regalloc"] = ra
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
                body = tidy((perm / "MINIMAL.cpp").read_text().splitlines())
                (FARM / "clean" / f"{re.sub(r'[^\w.]', '_', mangled)[:120]}.cpp").write_text(
                    f"// {pretty} [{mangled}] in {src}: permuter result reduced to its minimal change\n"
                    f"// diff against the draft:\n" + "".join(f"// {l}\n" for l in entry["diff"].splitlines())
                    + "\n" + body)
                if entry["status"] == "clean":
                    changed = sum(1 for l in entry["diff"].splitlines() if l[:1] in "+-" and l[:3] not in ("+++", "---"))
                    entry["applied"] = apply_match(src, mangled, pretty, body, f"{changed} changed lines from the draft")
                    print(f"  apply: {entry['applied']}", flush=True)
        if entry["status"] == "setup_failed":
            entry.pop("hash")  # a tooling problem, not a verdict: retry next round
        print(f"  -> {entry['status']} (best score {entry['best_score']})", flush=True)
        results[mangled] = entry
        RESULTS.write_text(json.dumps(results, indent=1))


if __name__ == "__main__":
    main()
