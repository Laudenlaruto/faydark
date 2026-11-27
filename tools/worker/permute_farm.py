#!/usr/bin/env python3
"""Permuter farm: keep decomp-permuter busy on near-miss drafts while the agent
waits for its quota, and triage what it finds.

    .venv/bin/python tools/worker/permute_farm.py [--budget 50] [--per-function 10] [-j 16]

Near misses (same size, mostly register allocation and statement order) are what
the permuter is for, and what an agent wastes compiles on. Each round:

  1. scores every NONMATCHING draft (tools/match.py, aligned similarity) and ranks
     them, together with exhausted model candidates from
     build/candidates/permuter-queue/: same size as retail first, then by aligned
     score (>= 80%);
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
and left for the agent, as are `improved-clean` results). A clean match from a
model candidate is instead staged in build/candidates/matched/ for the agent to
integrate; improved clean candidates are returned to their queue entry.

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
from permute import file_scope_declarations  # noqa: E402
from minimize_perm import body_end  # noqa: E402

PY = str(ROOT / ".venv" / "bin" / "python")
FARM = ROOT / "build" / "permute-farm"
RESULTS = FARM / "results.json"
MODEL_QUEUE = ROOT / "build" / "candidates" / "permuter-queue"
MODEL_SOURCES = ROOT / "build" / "candidates" / "permuter-sources"
MODEL_MATCHED = ROOT / "build" / "candidates" / "matched"
AGENT_LOCK = ROOT / "build" / ".agent.lock"
RETRY_AFTER = 7 * 86400
# a setup failure is retried once the draft or this tooling changes, not every round
# the farm's own tools: results that failed for a tooling reason are retried when one of them changes
TOOLS = hashlib.sha1(b"".join((ROOT / f).read_bytes() for f in (
    "tools/permute.py", "tools/permute_cxx.py", "tools/minimize_perm.py", "tools/fakematch.py",
    "tools/worker/permute_farm.py"))).hexdigest()[:8]
TOOLING_FAILURES = ("setup_failed", "minimize_failed")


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
    block = text[start:endif]
    if re.search(r"(?m)^\s*#\s*endif\b", text[start:m.start()]):
        return "not in a NONMATCHING block"  # the nearest one closed before the function
    if re.search(r"(?m)^\s*#\s*(?:if|ifdef|ifndef|else|elif|endif)\b", block[len("#ifdef NONMATCHING"):]):
        return "the NONMATCHING block has nested conditionals"
    # A block can hold several drafts: the others keep their own guard. The function's own comment lines
    # (the draft's notes, just above it) go with it, replaced by the farm's line.
    inner = text.index("\n", start) + 1
    lines_before = text[inner:m.start()].splitlines(keepends=True)
    while lines_before and lines_before[-1].strip().startswith("//"):
        lines_before.pop()
    before, after = "".join(lines_before), text[end_def:endif]

    def guard(part: str) -> str:
        if not part.strip():
            return ""
        if not any(l.strip() and not l.strip().startswith("//") for l in part.splitlines()):
            return part.strip("\n") + "\n"  # comments only: about the block, keep them unguarded
        return "#ifdef NONMATCHING\n" + part.strip("\n") + "\n#endif\n"

    if tree_dirty():
        return "the tree has edits the farm did not make"
    before_text = guard(before) + "\n" if before.strip() else ""
    after_text = "\n\n" + guard(after).rstrip("\n") if after.strip() else ""
    new_text = (text[:start] + before_text + f"// Matched by the permuter farm ({summary}).\n"
                + body.rstrip("\n") + after_text + text[endif + len("#endif"):])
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
    # stage only what this function changed: the file, the listing, and the yaml configure regenerates
    subprocess.run(["git", "add", "--", str(src), "config/decompiled.txt", "config/SLUS_205.65.yaml"], cwd=ROOT)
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


def tree_dirty() -> bool:
    """src/ or config/ has uncommitted changes (someone working by hand, or an agent's
    leftovers): the farm then neither applies nor commits anything."""
    r = subprocess.run(["git", "status", "--porcelain", "--", "src", "config"], cwd=ROOT,
                       capture_output=True, text=True)
    return bool(r.stdout.strip())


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
    return text[m.start():body_end(text, m.end() - 1)]


def candidate_function_span(code: str, pretty: str) -> tuple[int, int] | None:
    """Find the requested C++ definition inside a staged model candidate."""
    qualified = pretty.split("(", 1)[0].strip()
    match = re.search(
        rf"(?m)^[\w:*&<> \t]*\b{re.escape(qualified)}\s*\([^;{{}}]*\)"
        rf"\s*(?:(?:\b(?:const|volatile|override|final|noexcept)\b|&&|&)\s*)*\{{",
        code,
    )
    if not match:
        return None
    return match.start(), body_end(code, match.end() - 1)


def write_json_atomic(path: Path, data: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_suffix(path.suffix + ".tmp")
    temporary.write_text(json.dumps(data, indent=1))
    temporary.replace(path)


def update_model_candidate(record: dict, status: str, **fields) -> None:
    """Persist farm lifecycle transitions beside the queued model source."""
    candidate_id = record["id"]
    path = MODEL_QUEUE / f"{candidate_id}.json"
    latest = json.loads(path.read_text()) if path.is_file() else dict(record)
    previous_status = latest.get("farm_status", "queued")
    now = time.time()
    if previous_status != status:
        history = latest.setdefault("farm_history", [])
        history.append({
            "status": previous_status,
            "at": latest.get("farm_updated_at", latest.get("queued_at")),
            "score": latest.get("score"),
            "detail": latest.get("farm_detail", ""),
        })
        del history[:-30]
    latest.update(fields)
    latest["farm_status"] = status
    latest["farm_updated_at"] = now
    record.update(latest)
    write_json_atomic(path, latest)


_UNIT_SRC = None


def unit_source(unit: str | None) -> str | None:
    """The unit's source file now: where most of its matched functions live (as the candidate
    service decides). Functions move between files, so a queued candidate's scope can go stale."""
    global _UNIT_SRC
    if _UNIT_SRC is None:
        _UNIT_SRC = {}
        try:
            smap = json.loads((ROOT / "build" / "symbol_map.json").read_text())
        except (OSError, ValueError):
            return None
        unit_of = {fn["name"]: f["file"] for f in smap["files"] for fn in f["functions"]}
        votes = {}
        for line in (ROOT / "config" / "decompiled.txt").read_text().splitlines():
            parts = line.split()
            if len(parts) > 1 and not parts[0].startswith("#") and parts[0] in unit_of:
                v = votes.setdefault(unit_of[parts[0]], {})
                v[parts[1]] = v.get(parts[1], 0) + 1
        _UNIT_SRC = {u: max(v, key=v.get) for u, v in votes.items()}
    return _UNIT_SRC.get(unit)


def carried_declarations(record: dict, code: str, source: Path, scope: str) -> str:
    """One-line externs and prototypes from the file the candidate was first compiled in, for the
    names its code uses that the unit's current file doesn't declare (they stayed behind when
    functions moved)."""
    original = (ROOT / record["src"]).resolve()
    if original == source or not original.is_relative_to(ROOT.resolve()) or not original.is_file():
        return ""
    used = set(re.findall(r"\b[A-Za-z_]\w*\b", code))
    known = set(re.findall(r"\b[A-Za-z_]\w*\b", scope))
    out = []
    for line in file_scope_declarations(original.read_text(errors="replace")).splitlines():
        m = (re.match(r"\s*extern\b[^{}()]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*$", line)
             or re.match(r"[^{}=]*?\b(\w+)\s*\([^{}]*\)\s*;\s*$", line))
        if m and m.group(1) in used and m.group(1) not in known:
            out.append(line.strip())
    return "".join(f"{l}\n" for l in out)


def candidate_source(record: dict) -> Path:
    """Build a throwaway translation unit with the original unit's compile scope."""
    candidate_id = record.get("id", "")
    if not re.fullmatch(r"[0-9a-f]{40}", candidate_id):
        raise ValueError(f"invalid model candidate ID: {candidate_id!r}")
    relative = Path(unit_source(record.get("unit")) or record["src"])
    source = (ROOT / relative).resolve()
    if not source.is_relative_to(ROOT.resolve()) or not source.is_file():
        raise ValueError(f"invalid model candidate scope path: {record['src']!r}")
    source_text = source.read_text(errors="replace")
    includes = []
    for header in re.findall(r'(?m)^\s*#include "([^"]+)"', source_text):
        header_path = (source.parent / header).resolve()
        if header_path.is_file():
            includes.append(f'#include "{header_path}"\n')
    declarations = file_scope_declarations(source_text, inline_bodies=True)
    code = re.sub(r"(?m)^\s*#\s*include\b.*$", "", record["code"])
    declarations += carried_declarations(record, code, source, source_text)
    text = "".join(includes) + declarations + "\n" + code + "\n"
    path = MODEL_SOURCES / f"{candidate_id}.cpp"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    return path


def stage_model_match(record: dict, code: str) -> Path:
    """Stage a farm-verified model candidate for Claude's normal integration pass."""
    name = record["function"]
    safe_name = re.sub(r"[^\w.]", "_", name)[:120]
    path = MODEL_MATCHED / f"{safe_name}.cpp"
    if path.exists():
        return path
    body = (
        f"// {record['pretty']} [{name}]\n"
        f"// unit {record['unit']}, scope of {record['src']}\n"
        f"// matched by {record['model']} + permuter farm\n\n"
        f"{code.rstrip()}\n"
    )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(body)
    return path


def score_model_candidate(path: Path, record: dict) -> dict:
    """Measure a staged mismatch using the same real matcher as source drafts."""
    run = subprocess.run(
        [PY, "tools/match.py", str(path), record["function"]],
        cwd=ROOT, capture_output=True, text=True,
    )
    match_line = next(
        (line for line in run.stdout.splitlines()
         if line.startswith(f"-- {record['pretty']}:")
         or line == f"OK {record['pretty']}"),
        None,
    )
    if run.returncode != 0:
        return {
            "error": " ".join(l.strip() for l in run.stderr.splitlines()
                              if re.search(r"undeclared|error|parse|Syntax", l))[:500]
                     or "candidate did not compile in the farm scope"
        }
    if match_line and match_line.startswith("OK "):
        return {"exact": True, "aligned": 1, "total": 1, "same_size": True}
    sizes = re.search(r"size (0x[0-9a-f]+) vs (0x[0-9a-f]+), aligned (\d+)/(\d+)", match_line or "")
    if not sizes:
        return {"error": "matcher did not report the candidate function's instruction score"}
    return {
        "exact": False,
        "same_size": sizes.group(1) == sizes.group(2),
        "aligned": int(sizes.group(3)),
        "total": int(sizes.group(4)),
    }


def compiler_generated(src: Path, mangled: str) -> bool:
    """A type-info function, or a destructor the source never writes out: the compiler makes them with the
    vtable, there is no source to permute (they failed setup, "could not find the definition"), and they
    match when the class's layout and first virtual function do."""
    if mangled.startswith("__tf"):
        return True
    if mangled.startswith("_$_"):
        d = demangle(mangled)
        if not d.cls or not d.name:
            return True
        written = rf"\b{re.escape(d.cls.split('::')[-1])}\s*::\s*{re.escape(d.name)}\s*\("
        return not re.search(written, (ROOT / src).read_text(errors="replace"))
    return False


def is_fakematch(src: Path, pretty: str) -> bool:
    """The draft's comment already says only a trick matches it."""
    qual = pretty.split("(")[0]
    text = src.read_text(errors="replace")
    m = re.search(rf"^[\w:*&<> \t]*\b{re.escape(qual)}\s*\([^;{{]*\)\s*\n?\{{", text, re.M)
    if not m:
        return False
    block = text[text.rfind("#ifdef NONMATCHING", 0, m.start()):m.start()]
    return "FAKEMATCH" in block


def hint_file(mangled: str) -> Path:
    """PERM_ hints the agent wrote for a draft (tools/permute.py uses them in place of the unit's text)."""
    return ROOT / "src" / "perm" / f"{re.sub(r'[^\w.]', '_', mangled)[:120]}.cpp"


def draft_hash(src: str, pretty: str, mangled: str) -> str:
    h = hashlib.sha1(function_text(ROOT / src, pretty).encode()).hexdigest()[:12]
    hint = hint_file(mangled)
    return h + hashlib.sha1(hint.read_bytes()).hexdigest()[:8] if hint.exists() else h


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
    # results of compiler-made functions, from before they were skipped: no longer farm work
    results = {k: v for k, v in results.items()
               if not (isinstance(v, dict) and v.get("src", "").startswith("src/")
                       and (ROOT / v["src"]).exists() and compiler_generated(Path(v["src"]), k))}

    matched = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
               if l.split() and not l.startswith("#")}
    work = []
    drafts = [d for d in score_drafts() if d[1] not in matched
              and d[4] <= a.max_insns and not compiler_generated(d[0], d[1])]
    def due(d):
        src, mangled, pretty = d[0], d[1], d[2]
        h = draft_hash(src, pretty, mangled)
        prev = results.get(mangled, {})
        # a tooling failure counts only under the tools that produced it (older ones lack the suffix)
        ok = (f"{h}/{TOOLS}",) if prev.get("status") in TOOLING_FAILURES else (h, f"{h}/{TOOLS}")
        recent = prev.get("hash") in ok and time.time() - prev.get("last_run", 0) < RETRY_AFTER
        return not recent and not is_fakematch(ROOT / src, pretty)

    for src, mangled, pretty, aligned, total, same in drafts:
        if due((src, mangled, pretty, aligned, total, same)):
            body_hash = draft_hash(src, pretty, mangled)
            work.append({
                "src": src, "mangled": mangled, "pretty": pretty,
                "aligned": aligned, "total": total, "same": same,
                "kind": "draft", "record": None, "hash": body_hash,
            })

    if MODEL_QUEUE.is_dir():
        for descriptor in sorted(MODEL_QUEUE.glob("*.json")):
            try:
                record = json.loads(descriptor.read_text())
                candidate_path = candidate_source(record)
            except (OSError, ValueError, KeyError, TypeError) as error:
                print(f"skipping model candidate {descriptor.name}: {error}", flush=True)
                continue
            if record["function"] in matched:
                update_model_candidate(record, "integrated")
                continue
            fingerprint = hashlib.sha1(candidate_path.read_bytes()).hexdigest()[:12]
            result_key = f"candidate:{record['id']}"
            previous = results.get(result_key, {})
            if previous.get("staged_match"):
                update_model_candidate(record, "staged_match")
                continue
            if (previous.get("hash") in ((f"{fingerprint}/{TOOLS}",) if previous.get("status") in TOOLING_FAILURES
                                         else (fingerprint, f"{fingerprint}/{TOOLS}"))
                    and time.time() - previous.get("last_run", 0) < RETRY_AFTER):
                continue
            if previous.get("hash") == fingerprint and previous.get("status") == "too_large":
                continue
            scored = score_model_candidate(candidate_path, record)
            if "error" in scored:
                print(f"model candidate {record['pretty']}: {scored['error']}", flush=True)
                update_model_candidate(record, "setup_failed", farm_detail=scored["error"])
                results[result_key] = {
                    "src": str(candidate_path.relative_to(ROOT)),
                    "pretty": record["pretty"], "hash": f"{fingerprint}/{TOOLS}",
                    "last_run": time.time(), "status": "setup_failed",
                    "detail": scored["error"],
                }
                RESULTS.write_text(json.dumps(results, indent=1))
                continue
            if scored["exact"]:
                staged = stage_model_match(record, record["code"])
                update_model_candidate(
                    record, "staged_match",
                    farm_detail="candidate matched in the local scope before permutation",
                    staged_match=str(staged.relative_to(ROOT)),
                )
                results[result_key] = {
                    "src": str(candidate_path.relative_to(ROOT)),
                    "pretty": record["pretty"], "hash": fingerprint,
                    "last_run": time.time(), "status": "candidate_match_staged",
                    "staged_match": str(staged.relative_to(ROOT)),
                }
                RESULTS.write_text(json.dumps(results, indent=1))
                print(f"model candidate {record['pretty']}: exact match, staged for Claude", flush=True)
                continue
            if scored["total"] > a.max_insns:
                update_model_candidate(
                    record, "too_large",
                    farm_detail=f"{scored['total']} instructions exceeds the farm limit",
                )
                results[result_key] = {
                    "src": str(candidate_path.relative_to(ROOT)),
                    "pretty": record["pretty"], "hash": fingerprint,
                    "last_run": time.time(), "status": "too_large",
                    "detail": f"{scored['total']} instructions exceeds the farm limit",
                }
                RESULTS.write_text(json.dumps(results, indent=1))
                continue
            update_model_candidate(record, "queued")
            work.append({
                "src": candidate_path.relative_to(ROOT),
                "mangled": record["function"], "pretty": record["pretty"],
                "aligned": scored["aligned"], "total": scored["total"],
                "same": scored["same_size"], "kind": "model",
                "record": record, "hash": fingerprint,
                "result_key": result_key,
            })

    ratio_item = lambda item: item["aligned"] / max(item["total"], 1)  # noqa: E731
    hinted = lambda item: item["kind"] == "draft" and hint_file(item["mangled"]).exists()  # noqa: E731
    order_item = lambda item: (not hinted(item), not item["same"], -ratio_item(item))  # noqa: E731
    ranked = sorted((item for item in work if ratio_item(item) >= a.min_aligned),
                    key=order_item)
    per_function = a.per_function
    if ranked:
        print(f"{len(drafts)} source drafts and {sum(item['kind'] == 'model' for item in work)} model candidates; "
              f"{len(ranked)} near misses due (>= {a.min_aligned:.0%} aligned)", flush=True)
    else:
        ranked = sorted(
            (item for item in work
             if a.wide_aligned <= ratio_item(item) < a.min_aligned),
            key=order_item,
        )
        per_function = a.per_function * 2
        print(f"{len(drafts)} source drafts and {sum(item['kind'] == 'model' for item in work)} model candidates; "
              f"near misses all tried: second tier, {len(ranked)} drafts due "
              f"(>= {a.wide_aligned:.0%} aligned, {per_function:g} min each)", flush=True)

    for item in ranked:
        src, mangled, pretty = item["src"], item["mangled"], item["pretty"]
        al, tot, same = item["aligned"], item["total"], item["same"]
        if time.time() > deadline - per_function * 60:
            print("budget used", flush=True)
            break
        if agent_running() or agent_could_start():
            print("the agent is starting (or could): stopping", flush=True)
            break
        if (ROOT / "build" / ".farm.pause").exists():
            print("paused (build/.farm.pause): stopping", flush=True)
            break
        h = item["hash"]
        ra = None
        if same and item["kind"] == "draft":
            ra = regalloc_verdict(src, mangled, al, tot)
            print(f"registers {pretty}: {ra['verdict']}" + (f" ({ra.get('best')})" if ra.get("best") else ""), flush=True)
        if item["kind"] == "model":
            update_model_candidate(
                item["record"], "processing",
                farm_detail=f"permuter running at {al}/{tot} aligned",
            )
        print(f"permuting {pretty} ({al}/{tot} aligned, {'same size' if same else 'size differs'})", flush=True)
        perm = ROOT / "build" / "permute" / mangled
        subprocess.run(["rm", "-rf", str(perm)])
        r = subprocess.run(["timeout", str(int(per_function * 60)), PY, "tools/permute.py", str(src), mangled,
                            f"-j{a.j}", "--stop-on-zero"], cwd=ROOT, capture_output=True, text=True)
        entry = {"src": str(src), "pretty": pretty, "aligned": f"{al}/{tot}", "same_size": same, "hash": h,
                 "last_run": time.time(), "best_score": best_score(perm), "status": "none"}
        if item["kind"] == "model":
            entry["kind"] = "model_candidate"
            entry["function"] = item["record"]["function"]
            entry["model"] = item["record"]["model"]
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
                if item["kind"] == "model" and entry["status"] == "clean":
                    span = candidate_function_span(item["record"]["code"], pretty)
                    if span:
                        updated_code = (
                            item["record"]["code"][:span[0]] + body
                            + item["record"]["code"][span[1]:]
                        )
                        staged = stage_model_match(item["record"], updated_code)
                        entry["staged_match"] = str(staged.relative_to(ROOT))
                        print(f"  staged exact model candidate for Claude: {entry['staged_match']}", flush=True)
                    else:
                        entry["apply_error"] = "could not find candidate function to stage"
                elif item["kind"] == "model" and entry["status"] == "improved-clean":
                    span = candidate_function_span(item["record"]["code"], pretty)
                    if span:
                        item["record"]["code"] = (
                            item["record"]["code"][:span[0]] + body
                            + item["record"]["code"][span[1]:]
                        )
                        improved_path = candidate_source(item["record"])
                        improved_score = score_model_candidate(improved_path, item["record"])
                        if "error" in improved_score:
                            entry["apply_error"] = (
                                "improved candidate failed local rescore: "
                                + improved_score["error"]
                            )
                        else:
                            item["record"]["score"] = improved_score["aligned"]
                            item["record"]["total"] = improved_score["total"]
                            item["record"]["detail"] = "Updated by permuter farm; retry this improved candidate."
                            item["record"]["queued_at"] = time.time()
                            write_json_atomic(MODEL_QUEUE / f"{item['record']['id']}.json", item["record"])
                            entry["candidate_updated"] = True
                    else:
                        entry["apply_error"] = "could not locate candidate function to update"
                elif entry["status"] == "clean":
                    changed = sum(1 for l in entry["diff"].splitlines() if l[:1] in "+-" and l[:3] not in ("+++", "---"))
                    entry["applied"] = apply_match(src, mangled, pretty, body, f"{changed} changed lines from the draft")
                    print(f"  apply: {entry['applied']}", flush=True)
        if entry["status"] in TOOLING_FAILURES:
            entry["hash"] = f"{entry['hash']}/{TOOLS}"  # a tooling problem: retry when the tools or the draft change
        if item["kind"] == "model":
            lifecycle_status = {
                "clean": "staged_match" if entry.get("staged_match") else "staging_failed",
                "improved-clean": "improved" if entry.get("candidate_updated") else "update_failed",
                "fake": "rejected_fake",
                "permissive": "rejected_fake",
                "improved-fake": "rejected_fake",
                "setup_failed": "setup_failed",
                "no_gain": "no_gain",
                "lost": "lost",
            }.get(entry["status"], entry["status"])
            update_model_candidate(
                item["record"], lifecycle_status,
                farm_detail=entry.get("apply_error", entry.get("detail", entry["status"])),
                farm_aligned=f"{al}/{tot}",
                farm_best_score=entry.get("best_score"),
                farm_result_key=item["result_key"],
            )
        print(f"  -> {entry['status']} (best score {entry['best_score']})", flush=True)
        result_key = item.get("result_key", mangled)
        results[result_key] = entry
        RESULTS.write_text(json.dumps(results, indent=1))


if __name__ == "__main__":
    main()
