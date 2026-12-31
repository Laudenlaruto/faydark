#!/usr/bin/env python3
"""Read-only web dashboard for the unattended decompilation on the worker host.

    .venv/bin/python tools/worker/dashboard.py [--port 8765]

Serves tools/worker/dashboard.html and two JSON/text endpoints built from what
the agent runs leave behind; it never writes to the repo:
  /api/status   agent state, quota, progress (+ history from git), queue,
                runs, NONMATCHING drafts, what's left (docs/remaining.md), permuter results, model candidates,
                recent commits
  /api/log      tail of one run's log (?name=20261022-1903&lines=400)
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import threading
import time
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from elftools.elf.elffile import ELFFile  # noqa: E402

ORIG = ROOT / "iso" / "SLUS_205.65"
LOGDIR = ROOT / "build" / "agent-logs"
LOCK = ROOT / "build" / ".agent.lock"
UNTIL = ROOT / "build" / ".agent.limited-until"
REASON = ROOT / "build" / ".agent.limited-reason"
PAUSE = ROOT / "build" / ".agent.pause"
INTERACTIVE = ROOT / "build" / "interactive.json"  # tools/worker/interactive_status.py
HTML = Path(__file__).with_name("dashboard.html")
# the game's code: .text and the contiguous code block of .srs (as tools/progress.py)
CODE_RANGES = [(0x100000, 0x31B510), (0x01000000, 0x0118E53C)]
GAME_CODE = sum(b - a for a, b in CODE_RANGES)
LOG_NAME = re.compile(r"^\d{8}-\d{4}$")

_cache: dict = {}
_busy = threading.Lock()  # one status at a time: the first one after a start takes a while


def cached(key, stamp, fn):
    """fn() memoized until `stamp` changes."""
    hit = _cache.get(key)
    if hit and hit[0] == stamp:
        return hit[1]
    val = fn()
    _cache[key] = (stamp, val)
    return val


def git(*args) -> str:
    r = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
    return r.stdout


def mtime(p: Path) -> float:
    try:
        return p.stat().st_mtime
    except OSError:
        return 0.0


# ---------------------------------------------------------------- retail symbols

def retail_funcs():
    """{mangled: size} for every function in the game's code."""
    def load():
        out = {}
        e = ELFFile(open(ORIG, "rb"))
        for s in e.get_section_by_name(".symtab").iter_symbols():
            if s.name and s["st_info"]["type"] == "STT_FUNC" and s["st_size"]:
                a = s["st_value"]
                if any(lo <= a < hi for lo, hi in CODE_RANGES):
                    out.setdefault(s.name, s["st_size"])
        return out
    return cached("retail", mtime(ORIG), load)


def code_index():
    """(where, inside, outside): where maps a name of config/decompiled.txt to its (address, size); inside and outside are the
    {address: size} of the functions in the main code (CODE_RANGES) and of those stored elsewhere (template code between the data
    of .srs). Statics that share a name are listed as name_ADDRESS."""
    def load():
        by_name, inside, outside = {}, {}, {}
        e = ELFFile(open(ORIG, "rb"))
        for s in e.get_section_by_name(".symtab").iter_symbols():
            if s.name and s["st_info"]["type"] == "STT_FUNC" and s["st_size"]:
                a, z = s["st_value"], s["st_size"]
                by_name.setdefault(s.name, []).append((a, z))
                (inside if any(lo <= a < hi for lo, hi in CODE_RANGES) else outside)[a] = z
        where = {}
        for n, v in by_name.items():
            where[n] = v[0]
            for a, z in v:
                where[f"{n}_{a:08X}"] = (a, z)
        return where, inside, outside
    return cached("code-index", mtime(ORIG), load)


def tally(names) -> dict:
    """The matched functions and bytes of a list of names, in the main code and elsewhere. `listed` is all of them."""
    where, inside, outside = code_index()
    addrs = {where[n][0] for n in names if n in where}
    a, b = [x for x in addrs if x in inside], [x for x in addrs if x in outside]
    return {"functions": len(a), "bytes": sum(inside[x] for x in a),
            "other_functions": len(b), "other_bytes": sum(outside[x] for x in b), "listed": len(set(names))}


def with_same_address(done: set) -> set:
    """`done` and every other name of those functions: file statics that share a name are listed as name_ADDRESS, the symbol map has the name."""
    where = code_index()[0]
    addrs = {where[n][0] for n in done if n in where}
    return done | {n for n, (a, _) in where.items() if a in addrs}


def parse_decompiled(text: str) -> list[str]:
    return [l.split()[0] for l in text.splitlines() if l.strip() and not l.lstrip().startswith("#")]


def all_functions() -> int:
    """All functions of config/symbol_addrs.txt, the total that `listed` counts towards (as in README.md)."""
    p = ROOT / "config" / "symbol_addrs.txt"
    return cached("all-functions", mtime(p), lambda: p.read_text(errors="replace").count("// type:func"))


def inferred_functions() -> set[str]:
    """config/inferred.txt: exact, but a detail of the source is a guess. Shown apart, not as matched."""
    p = ROOT / "config" / "inferred.txt"
    return set(parse_decompiled(p.read_text())) if p.exists() else set()


# ---------------------------------------------------------------- progress

def progress_history(head: str):
    """One point per day (the day's last commit that changed config/decompiled.txt), and every such commit of the last two days."""
    def load():
        pts, days, recent = [], {}, time.time() - 2 * 86400
        for line in git("log", "--reverse", "--format=%H%x09%ct%x09%s", "--", "config/decompiled.txt").splitlines():
            t = int(line.split("\t", 2)[1])
            days[t if t > recent else -(t // 86400)] = line
        for line in days.values():
            h, t, subject = line.split("\t", 2)
            names = cached(("decomp-at", h), h, lambda: parse_decompiled(git("show", f"{h}:config/decompiled.txt")))
            pts.append({"t": int(t), "commit": h[:7], "subject": subject,
                        **tally(set(names) - inferred_functions())})
        return pts
    return cached("history", head, load)


def list_changes(head: str):
    """[(time, functions added)] of every commit that changed config/decompiled.txt."""
    def load():
        out, t = [], 0
        for line in git("log", "--numstat", "--format=@%ct", "--", "config/decompiled.txt").splitlines():
            if line.startswith("@"):
                t = int(line[1:])
            elif line.strip():
                a, b = line.split()[:2]
                out.append((t, int(a) - int(b)))
        return out
    return cached("changes", head, load)


def unit_functions():
    """{unit file (e.g. main/Creature): [mangled]} from tools/symbol_map.py's output."""
    p = ROOT / "build" / "symbol_map.json"
    def load():
        if not p.exists():
            return {}
        return {f["file"]: [fn["name"] for fn in f["functions"]] for f in json.loads(p.read_text())["files"]}
    return cached("unitfuncs", mtime(p), load)


def queue(done: set):
    def units():
        files = unit_functions()
        out = []
        for line in (ROOT / "config" / "decomp_queue.txt").read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            parts = line.split()
            status, unit = parts[0], parts[1]
            nums = [p for p in parts if p.isdigit()]
            # "main/initFile+lumpFind+ResourceMap" = three files of main/
            region = unit.split("/", 1)[0]
            funcs = [n for part in unit.split("/", 1)[-1].split("+") for n in files.get(f"{region}/{part}", [])]
            out.append({"status": status, "unit": unit,
                        "functions": int(nums[-2]) if len(nums) >= 2 else len(funcs),
                        "bytes": int(nums[-1]) if nums else 0, "names": funcs})
        return out
    q = cached("queue", mtime(ROOT / "config" / "decomp_queue.txt"), units)
    return [{k: v for k, v in u.items() if k != "names"} | {"matched": sum(1 for n in u["names"] if n in done)}
            for u in q]


def nonmatching():
    """Functions left in `#ifdef NONMATCHING`, with the reason comment above them."""
    out = []
    for src in sorted((ROOT / "src").rglob("*.c*")):
        lines = src.read_text(errors="replace").splitlines()
        for i, l in enumerate(lines):
            if l.strip() != "#ifdef NONMATCHING":
                continue
            reason, j = [], i + 1
            while j < len(lines) and lines[j].strip().startswith("//"):
                reason.append(lines[j].strip()[2:].strip())
                j += 1
            # the first definition in the block (skip the declarations it may start with)
            name = None
            while j < len(lines) and not lines[j].startswith("#endif"):
                m = re.match(r"[^;/]*?([\w:~]+)\s*\([^;]*$", lines[j])
                if m and not lines[j].lstrip().startswith(("extern", "typedef", "inline", "static inline")):
                    name = m.group(1)
                    break
                j += 1
            out.append({"file": str(src.relative_to(ROOT)), "line": i + 1,
                        "function": name or "?", "reason": " ".join(reason)})
    return out


# the area of a function whose source is in one of these folders
FOLDERS = [("src/lib/libxml2/", "libxml2"), ("src/lib/zlib/", "zlib"), ("src/lib/dnas/", "DNAS"), ("src/lib/sce/", "SCE SDK"),
           (("src/lib/bsafe/", "src/lib/ssleay", "src/lib/libtomcrypt"), "Crypto"), (("src/lib/gsm", "src/lib/lg"), "Sound"),
           (("src/lib/newlib", "src/lib/libio", "src/lib/libstdc++", "src/lib/gcc", "src/runtime/"), "C/C++ runtime")]


def area_of(name: str, address: int, source: str | None, label: str) -> str:
    """The area of a function: where its source is; for what has none, or for the game's and the engine's folders, the symbol map's guess helps."""
    if source is None:
        dnas = 0x1229AD8 <= address < 0x1258000 or 0x131A2C8 <= address < 0x1340000
        return "DNAS" if (dnas and not label.startswith("C/C++")) or "dnas" in name.lower() else label      # (strncat stands among it)
    for folder, area in FOLDERS:
        if source.startswith(folder):
            return label if area == "SCE SDK" and label.startswith("Video") else area
    if source.startswith("src/main/"):
        return label if label.startswith(("Pawn", "Sound")) else "Game code"
    return label if label.startswith(("Network", "Online", "C/C++", "Sound", "Video")) else "Snowblind engine"


def subsystems():
    """{area: {"funcs": {name: size}, "names": {base name}}} of every function of config/symbol_addrs.txt. The base name is the pretty name before "("
    so that NONMATCHING drafts (named without their arguments) can be placed."""
    symbols, smap, listed = ROOT / "config" / "symbol_addrs.txt", ROOT / "build" / "symbol_map.json", ROOT / "config" / "decompiled.txt"
    def load():
        labels, pretty = {}, {}
        if smap.exists():
            for f in json.loads(smap.read_text())["files"]:
                for fn in f["functions"]:
                    a = fn["addr"] if isinstance(fn["addr"], int) else int(fn["addr"], 16)
                    labels[a], pretty[a] = f["subsystem"], fn["pretty"].split("(")[0]
        source = {p[0]: p[1] for p in (l.split() for l in listed.read_text(errors="replace").splitlines()) if len(p) > 1 and not p[0].startswith("#")}
        out = {}
        for m in re.finditer(r"(?m)^(\S+) = 0x(\w+); // type:func size:0x(\w+)", symbols.read_text(errors="replace")):
            name, a = m[1], int(m[2], 16)
            s = out.setdefault(area_of(name, a, source.get(name), labels.get(a, "Game code")), {"funcs": {}, "names": set()})
            s["funcs"][name] = int(m[3], 16)
            s["names"].add(pretty.get(a, name))
        merged = {}         # one key per area: "Sound", not "Sound" and "Sound (...)"
        for k, s in out.items():
            t = merged.setdefault(k.split(" (")[0], {"funcs": {}, "names": set()})
            t["funcs"].update(s["funcs"]); t["names"] |= s["names"]
        return merged
    return cached("subsystems", (mtime(symbols), mtime(smap), mtime(listed)), load)


def remaining(done: set, drafts):
    """The recap table in docs/remaining.md, one row per subsystem, with the share
    done and the drafts of each counted live. Subsystems the file doesn't list get
    a bare row, so the table always covers the whole binary."""
    subs = subsystems()
    doc = ROOT / "docs" / "remaining.md"
    rows = []
    for l in (doc.read_text().splitlines() if doc.exists() else []):
        cells = [c.strip() for c in l.strip().strip("|").split("|")]
        if not l.lstrip().startswith("|") or len(cells) < 5 or cells[0] == "Area" or set(cells[0]) <= set("-: "):
            continue
        area, key, left, step, state = cells[:5]
        label = next((k for k in subs if k.startswith(key)), None) if key else None
        rows.append({"area": area, "subsystem": label or key, "left": left, "next": step, "status": state})
    listed = {r["subsystem"] for r in rows}
    rows += [{"area": k, "subsystem": k, "left": "", "next": "", "status": ""} for k in subs if k not in listed]
    for r in rows:
        s = subs.get(r["subsystem"])
        if not s:
            r.update(functions=None, done_functions=None, bytes=None, done_bytes=None, drafts=None)
            continue
        f = s["funcs"]
        r.update(functions=len(f), done_functions=sum(1 for n in f if n in done),
                 bytes=sum(f.values()), done_bytes=sum(z for n, z in f.items() if n in done),
                 drafts=sum(1 for d in drafts if d["function"] in s["names"]))
    return rows


def farm():
    """The permuter farm (tools/worker/permute_farm.py): state, current draft, results, log tail."""
    base = ROOT / "build" / "permute-farm"
    lock = ROOT / "build" / ".farm.lock"
    running = False
    try:
        os.kill(int(lock.read_text().strip()), 0)
        running = True
    except (OSError, ValueError):
        pass
    log_lines = (base / "farm.log").read_text(errors="replace").splitlines() if (base / "farm.log").exists() else []
    round_line = next((l for l in reversed(log_lines) if " drafts" in l and ("due" in l or "tier" in l or "near misses" in l)), "")
    current = None
    if running:
        last = next((i for i in range(len(log_lines) - 1, -1, -1) if log_lines[i].startswith("permuting ")), None)
        if last is not None and not any(l.lstrip().startswith("->") for l in log_lines[last + 1:]):
            dirs = sorted((d for d in (ROOT / "build" / "permute").glob("*") if d.is_dir() and not d.name.startswith("tmp")),
                          key=lambda d: d.stat().st_mtime, reverse=True)
            current = {"line": log_lines[last][len("permuting "):],
                       "since": dirs[0].stat().st_ctime if dirs else None,
                       "best": best_of(dirs[0]) if dirs else None}
    results = []
    try:
        for mangled, e in json.loads((base / "results.json").read_text()).items():
            results.append({"function": mangled, **{k: e.get(k) for k in (
                "pretty", "src", "aligned", "same_size", "status", "base_score", "best_score", "last_run", "applied", "detail",
                "regalloc")}})
    except (OSError, ValueError):
        pass
    results.sort(key=lambda r: -(r["last_run"] or 0))
    counts = {}
    for r in results:
        k = "applied" if r.get("applied") == "applied" else r["status"]
        counts[k] = counts.get(k, 0) + 1
    return {"running": running, "paused": (ROOT / "build" / ".farm.pause").exists(), "round": round_line,
            "current": current, "counts": counts, "results": results[:60], "log": log_lines[-14:]}


def model_candidates():
    """Lifecycle and recent outcomes for model candidates handed to the farm."""
    queue = ROOT / "build" / "candidates" / "permuter-queue"
    files = sorted(queue.glob("*.json")) if queue.is_dir() else []
    stamp = (len(files), max((mtime(path) for path in files), default=0))

    def load():
        records, errors = [], []
        for path in files:
            try:
                record = json.loads(path.read_text())
            except (OSError, ValueError) as error:
                errors.append(f"{path.name}: {error}")
                continue
            records.append({
                "id": record.get("id", path.stem),
                "function": record.get("function", ""),
                "pretty": record.get("pretty", ""),
                "model": record.get("model", ""),
                "status": record.get("farm_status", "queued"),
                "score": record.get("score"),
                "total": record.get("total"),
                "aligned": record.get("farm_aligned"),
                "detail": record.get("farm_detail", record.get("detail", "")),
                "updated": record.get("farm_updated_at", record.get("queued_at")),
                "staged_match": record.get("staged_match"),
                "history": record.get("farm_history", [])[-4:],
            })
        records.sort(key=lambda r: r["updated"] or 0, reverse=True)
        counts = {}
        for record in records:
            counts[record["status"]] = counts.get(record["status"], 0) + 1
        return {"counts": counts, "records": records[:60], "errors": errors}

    return cached("model-candidates", stamp, load)


def best_of(d: Path):
    best = None
    for s in d.glob("output-*/score.txt"):
        try:
            v = int(s.read_text().split()[0])
        except (ValueError, IndexError):
            continue
        best = v if best is None else min(best, v)
    return best


def permuter():
    out = []
    base = ROOT / "build" / "permute"
    if not base.is_dir():
        return out
    for d in sorted(base.iterdir()):
        if d.name.startswith("tmp") or not d.is_dir():  # name first: tmp files can be many
            continue
        scores = []
        for s in d.glob("output-*/score.txt"):
            try:
                scores.append(int(s.read_text().split()[0]))
            except (ValueError, IndexError):
                pass
        out.append({"function": d.name, "best": min(scores) if scores else None,
                    "outputs": len(scores), "updated": mtime(d)})
    out.sort(key=lambda p: -p["updated"])
    return out[:30]


# ---------------------------------------------------------------- agent runs

# why a run stopped before the agent started (first match wins)
STOP_REASONS = [
    (r"Could not resolve hostname|GitHub unreachable|Network is unreachable|Connection timed out", "GitHub unreachable (network down)"),
    (r"pull failed", "git pull failed (local changes or a rebase conflict)"),
    (r"queue and upstream candidate list are empty", "nothing left in the queue"),
    (r"quota gate: (.*?); next run", "weekly quota gate"),
    (r"paused; stopping", "paused"),
]


def parse_run(log: Path):
    jsonl = Path(str(log) + ".jsonl")
    def load():
        name = log.name[:-4]
        start = datetime.strptime(name, "%Y%m%d-%H%M").replace(tzinfo=timezone.utc).timestamp()
        text = log.read_text(errors="replace")
        run = {"name": name, "start": start, "end": None, "duration": None, "cost": None, "turns": None,
               "is_error": None, "limit": "hit your" in text and "limit" in text,
               "pushed": None, "autosaved": "auto-saved" in text,
               "stashed": "stashed" in text or "leftovers did not verify" in text,
               "capped": "stopped at the 5-hour cap" in text,
               "report": None, "quota": None, "quota_t": None, "tools": 0, "last_tool": None}
        m = re.findall(r"^pushed (\w+) (.*)$", text, re.M)
        if m:
            run["pushed"] = {"commit": m[-1][0], "subject": m[-1][1]}
        if jsonl.exists():
            for line in jsonl.read_text(errors="replace").splitlines():
                try:
                    e = json.loads(line)
                except ValueError:
                    continue
                t = e.get("type")
                if t == "rate_limit_event":
                    run["quota"] = e.get("rate_limit_info")
                elif t == "assistant":
                    for c in (e.get("message") or {}).get("content") or []:
                        if c.get("type") == "tool_use":
                            run["tools"] += 1
                            inp = c.get("input") or {}
                            run["last_tool"] = f'{c.get("name")}: {inp.get("command") or inp.get("file_path") or ""}'[:160]
                elif t == "result":
                    # a run resumed in the same session (tools/worker/agent-run.sh) has one result per part: duration
                    # and turns are the part's own, the cost is the session's so far
                    run["duration"] = (run["duration"] or 0) + (e.get("duration_ms") or 0) / 1000
                    run["cost"] = max(run.get("cost") or 0, e.get("total_cost_usd") or 0)
                    run["turns"] = (run.get("turns") or 0) + (e.get("num_turns") or 0)
                    run["is_error"] = e.get("is_error")
                    run["report"] = e.get("result")
            run["quota_t"] = mtime(jsonl)
        if "agent finished" in text:
            run["end"] = mtime(log)
        # a run that stopped before the agent started: say why, so the page can fold a streak of them into one row
        run["started"] = " agent (deadline" in text or run["tools"] > 0 or run["duration"] is not None
        if not run["started"]:
            run["end"] = run["end"] or mtime(log)
            run["stop"] = next((why for pat, why in STOP_REASONS if re.search(pat, text)), "stopped before the agent started")
        return run
    return cached(("run", log.name), (mtime(log), mtime(jsonl)), load)


def pause_state(now):
    """(paused, its end or None): an empty pause file lasts until it is removed, one that holds epoch seconds until then."""
    try:
        text = PAUSE.read_text().strip()
    except OSError:
        return False, None
    if not (text.isascii() and text.isdigit()):
        return True, None
    return now < int(text), int(text)


def interactive():
    """Workers and landings of the interactive session, or None when none of it was reported in the last day."""
    try:
        d = json.loads(INTERACTIVE.read_text())
        return d if time.time() - d["updated"] < 86400 else None
    except (OSError, ValueError, KeyError):
        return None


def paused_by_owner() -> bool:
    """The owner's own pause says "owner" (a landing under it adds a word); others are the short ones landings set."""
    try:
        return PAUSE.read_text().startswith("owner")
    except OSError:
        return False


def agent_state(runs):
    now = time.time()
    pid = None
    try:
        pid = int(LOCK.read_text().strip())
        os.kill(pid, 0)
        running = True
    except (OSError, ValueError):
        running = False
    until = None
    try:
        until = int(UNTIL.read_text().strip())
    except (OSError, ValueError):
        pass
    paused, paused_until = pause_state(now)
    if running:
        state = "running"
    elif paused:
        state = "paused"
    elif until and until > now:
        state = "limited"
    else:
        state = "idle"
    current = runs[0] if runs and running else None
    try:
        reason = REASON.read_text().strip() if state == "limited" else None
    except OSError:
        reason = None
    return {"state": state, "pid": pid if running else None, "limited_until": until, "limited_reason": reason,
            "paused": paused, "paused_by_owner": paused and paused_by_owner(), "paused_until": paused_until if paused else None, "current": current["name"] if current else None,
            "last_activity": max((mtime(Path(str(LOGDIR / current["name"]) + ".log.jsonl")),
                                  mtime(LOGDIR / (current["name"] + ".log")))) if current else None}


def status():
    with _busy:
        return build_status()


def build_status():
    head = git("rev-parse", "HEAD").strip()
    inferred = inferred_functions()
    done = set(parse_decompiled((ROOT / "config" / "decompiled.txt").read_text())) - inferred
    by_address = with_same_address(done)
    logs = sorted(LOGDIR.glob("*.log"), reverse=True) if LOGDIR.is_dir() else []
    runs = [parse_run(l) for l in logs if LOG_NAME.match(l.name[:-4])][:60]
    quota = next(({"info": r["quota"], "observed": r["quota_t"]} for r in runs if r["quota"]), None)
    hist = progress_history(head)
    changes = list_changes(head)
    drafts = nonmatching()
    for r in runs:
        end = r["end"] or time.time()
        r["functions_delta"] = sum(n for t, n in changes if r["start"] <= t <= end + 120)
    commits = [dict(zip(("commit", "t", "subject", "author"), l.split("\t", 3)))
               for l in git("log", "-20", "--format=%h%x09%ct%x09%s%x09%an").splitlines()]
    return {
        "now": time.time(), "head": head[:7],
        "agent": agent_state(runs),
        "quota": quota,
        "progress": {**tally(done), "inferred": len(inferred), "all_functions": all_functions(),
                     "total_functions": len(code_index()[1]), "total_bytes": sum(code_index()[1].values()),
                     "total_other_functions": len(code_index()[2]), "total_other_bytes": sum(code_index()[2].values())},
        "history": hist,
        "interactive": interactive(),
        "queue": queue(by_address),
        "runs": runs,
        "nonmatching": drafts,
        "remaining": remaining(done, drafts),
        "permuter": permuter(),
        "farm": farm(),
        "model_candidates": model_candidates(),
        "commits": commits,
    }


def tail(name: str, lines: int) -> str:
    if not LOG_NAME.match(name):
        return ""
    p = LOGDIR / f"{name}.log"
    if not p.exists():
        return ""
    data = p.read_text(errors="replace").splitlines()
    return "\n".join(data[-lines:])


def port() -> dict:
    """The port's page (/port): its steps from pc/dashboard/status.json, the live counts of pc/dashboard/port_status.py, its commits."""
    live = ROOT / "build" / "port.json"
    try:
        counts = json.loads(live.read_text())
    except (OSError, ValueError):
        counts = None
    return {"now": time.time(), "head": git("rev-parse", "--short=7", "HEAD").strip(), "status": json.loads((ROOT / "pc" / "dashboard" / "status.json").read_text()),
            "live": counts, "commits": [dict(zip(("commit", "t", "subject"), (h, int(s), m))) for h, s, m in
                                        (l.split("\t", 2) for l in git("log", "-8", "--format=%h%x09%ct%x09%s", "--", "pc").splitlines())]}


class Handler(BaseHTTPRequestHandler):
    def send(self, code, body: bytes, ctype):
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        u = urlparse(self.path)
        q = parse_qs(u.query)
        try:
            if u.path == "/":
                self.send(200, HTML.read_bytes(), "text/html; charset=utf-8")
            elif u.path == "/api/status":
                self.send(200, json.dumps(status()).encode(), "application/json")
            elif u.path in ("/port", "/port/"):
                self.send(200, (ROOT / "pc" / "dashboard" / "index.html").read_bytes(), "text/html; charset=utf-8")
            elif u.path == "/api/port":
                self.send(200, json.dumps(port()).encode(), "application/json")
            elif u.path == "/api/log":
                n = min(int(q.get("lines", ["400"])[0]), 5000)
                self.send(200, tail(q.get("name", [""])[0], n).encode(), "text/plain; charset=utf-8")
            else:
                self.send(404, b"not found", "text/plain")
        except Exception as e:  # keep serving; show the error instead
            self.send(500, f"{type(e).__name__}: {e}".encode(), "text/plain")

    def log_message(self, *a):
        pass


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="0.0.0.0")
    ap.add_argument("--port", type=int, default=int(os.environ.get("FAYDARK_DASH_PORT", 8765)))
    a = ap.parse_args()
    print(f"dashboard on http://{a.host}:{a.port}/", flush=True)
    ThreadingHTTPServer((a.host, a.port), Handler).serve_forever()


if __name__ == "__main__":
    main()
