#!/usr/bin/env python3
"""List a unit's functions and how far each one is.

    tools/unit.py main/Creature      # one unit (as named in config/decomp_queue.txt)
    tools/unit.py                    # the unit to work on: first `wip`, else first `todo`
    tools/unit.py --queue            # every queue label checked against the unit's real state
    tools/unit.py main/Creature --all   # matched functions listed one by one too (by default: counted per file)

Queue statuses (config/decomp_queue.txt):
  todo     nothing attempted yet
  wip      being worked on: some functions not attempted yet
  partial  every function attempted or deferred, some still NONMATCHING (or candidates to integrate)
  done     every function matched

Per function, in address order: matched (in config/decompiled.txt, with its
file), candidate (an AI model matched it through the n8n pipeline: the code is in
build/candidates/matched/, to integrate), nonmatching (inside `#ifdef NONMATCHING`
somewhere in src/), deferred (not attempted, and not for a unit's first pass: compiler-
generated, or DEFER_BYTES or larger), or todo.
Units come from build/symbol_map.json (tools/symbol_map.py iso/SLUS_205.65);
"main/a+b" means the files main/a and main/b.
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / "config" / "decomp_queue.txt"
CANDIDATES = ROOT / "build" / "candidates" / "matched"
# a function this large takes many runs: it doesn't hold its unit back from `partial`
DEFER_BYTES = 2048
# emitted by the compiler (global constructors, static initialisers): they come out of the
# unit's whole file, never from a function someone writes
GENERATED = ("_GLOBAL_$", "__static_initialization_and_destruction_")


def classify(fn, done, drafts) -> str:
    # a duplicate static is listed as name_<ADDR> (config/symbol_addrs.txt)
    if fn["name"] in done or f"{fn['name']}_{fn['addr']:08X}" in done:
        return "matched"
    if candidate_file(fn["name"]).exists():
        return "candidate"
    if fn["pretty"].split("(")[0] in drafts:
        return "nonmatching"
    if fn["name"].startswith(GENERATED) or fn["size"] >= DEFER_BYTES:
        return "deferred"
    return "todo"


def candidate_file(name: str) -> Path:
    """Where tools/worker/candidates.py saves a matched candidate."""
    return CANDIDATES / f"{re.sub(r'[^\w.]', '_', name)[:120]}.cpp"


def queue_units():
    for line in QUEUE.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            status, unit = line.split()[:2]
            yield status, unit


# a function definition starting in column 0: `T *Cls::name(args)` then `{` on the same line or the next
DEF = re.compile(r"[^\s;/=#{}][^;/=]*?\b([A-Za-z_][\w:~]*)\s*\([^;{}]*\)\s*(?:const\s*)?(\{.*)?$")


def nonmatching_names() -> set:
    """Qualified names (e.g. Creature::isEnemy) of drafts: defined inside #ifdef NONMATCHING, or a member function
    defined anywhere in src/ (a near miss compiled on purpose but not listed in config/decompiled.txt, such as a
    class's key function, see docs/decompiling.md). classify() tries `matched` first, so a listed function
    is never counted as a draft."""
    names = set()
    for src in (ROOT / "src").rglob("*.c*"):
        lines = src.read_text(errors="replace").splitlines()
        inside = False
        for i, line in enumerate(lines):
            st = line.strip()
            if st.split("//")[0].strip() == "#ifdef NONMATCHING":
                inside = True
            elif st.startswith("#endif"):
                inside = False
            elif inside and not st.startswith(("//", "extern", "typedef", "inline")):
                m = re.match(r"[^;/]*?((?:[\w:~]+::)?operator\s*[^\s(\w][^\s(]*|operator\s*\(\)|[\w:~]+)\s*\([^;]*$", line)
                if m:
                    names.add(m.group(1))
            m = DEF.match(line)
            # member functions only: a free function's name can be shared by several static functions
            if m and "::" in m.group(1) and not line.startswith(("extern", "typedef", "inline", "static inline")):
                nxt = lines[i + 1].strip() if i + 1 < len(lines) else ""
                if m.group(2) or nxt.startswith("{"):
                    names.add(m.group(1))
    return names


def unit_functions(files: dict, unit: str) -> list:
    region, rest = unit.split("/", 1)
    return [fn for part in rest.split("+") for fn in files.get(f"{region}/{part}", [])]


def status_of(funcs, done, drafts) -> tuple[str, dict]:
    """(computed queue status, counts) of a unit; None for a unit with no known
    functions (code without symbols: it isn't finished just because nothing is listed)."""
    counts = {"matched": 0, "candidate": 0, "nonmatching": 0, "deferred": 0, "todo": 0}
    if not funcs:
        return None, counts
    for fn in funcs:
        counts[classify(fn, done, drafts)] += 1
    if counts["matched"] == len(funcs):
        st = "done"
    elif counts["todo"] == 0 and counts["deferred"] < len(funcs):
        st = "partial"
    elif counts["todo"] + counts["deferred"] == len(funcs):
        st = "todo"
    else:
        st = "wip"
    return st, counts


def check_queue(files, done, drafts):
    """Each queue label against the computed status; exit 1 on a wrong `done`/`partial`."""
    wrong = 0
    for status, unit in queue_units():
        funcs = unit_functions(files, unit)
        st, c = status_of(funcs, done, drafts)
        ok = (st is None or status == st or (status in ("wip", "todo") and st in ("wip", "todo"))
              or (status == "wip" and st == "partial"))
        note = "" if ok else f"   <- should be {st}"
        wrong += not ok
        if status != "todo" or not ok:
            print(f"{status:8s} {unit:44s} {c['matched']:3d}/{len(funcs):3d} matched, {c['nonmatching']} nonmatching, "
                  f"{c['candidate']} candidate, {c['deferred']} deferred, {c['todo']} todo{note}")
    print("queue labels consistent" if not wrong else f"{wrong} wrong label(s)")
    sys.exit(1 if wrong else 0)


def main():
    smap = ROOT / "build" / "symbol_map.json"
    if not smap.exists():
        sys.exit("build/symbol_map.json is missing: run .venv/bin/python tools/symbol_map.py iso/SLUS_205.65")
    files = {f["file"]: f["functions"] for f in json.loads(smap.read_text())["files"]}
    if sys.argv[1:] == ["--queue"]:
        done = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
                if l.split() and not l.startswith("#")}
        check_queue(files, done, nonmatching_names())
    show_all = "--all" in sys.argv[1:]
    args = [a for a in sys.argv[1:] if a != "--all"]
    if args:
        unit = args[0]
    else:
        units = list(queue_units())
        smap_files = {f["file"]: f["functions"] for f in json.loads(smap.read_text())["files"]}
        listed = {l.split()[0] for l in (ROOT / "config" / "decompiled.txt").read_text().splitlines()
                  if l.split() and not l.startswith("#")}
        drafts_now = nonmatching_names()

        def open_work(u):
            # a unit whose functions are all matched, drafted or deferred has nothing for a first pass: skip it
            return status_of(unit_functions(smap_files, u), listed, drafts_now)[1]["todo"] > 0
        unit = (next((u for s, u in units if s == "wip" and open_work(u)), None)
                or next((u for s, u in units if s == "todo" and open_work(u)), None))
        if unit is None:
            sys.exit("queue empty: no wip or todo unit has a function left to try")
    region, rest = unit.split("/", 1)
    funcs = [fn for part in rest.split("+") for fn in files.get(f"{region}/{part}", [])]
    if not funcs:
        sys.exit(f"unknown unit {unit} (see build/symbol_map.json files)")

    done = {}
    for line in (ROOT / "config" / "decompiled.txt").read_text().splitlines():
        parts = line.split()
        if parts and not parts[0].startswith("#"):
            done[parts[0]] = parts[1] if len(parts) > 1 else "?"
    drafts = nonmatching_names()

    counts = {"matched": 0, "candidate": 0, "nonmatching": 0, "deferred": 0, "todo": 0}
    matched_in: dict[str, int] = {}
    print(f"{unit}")
    for fn in sorted(funcs, key=lambda f: f["addr"]):
        status = classify(fn, done, drafts)
        where = (done[fn["name"]] if status == "matched" else
                 str(candidate_file(fn["name"]).relative_to(ROOT)) if status == "candidate" else "")
        counts[status] += 1
        if status == "matched" and not show_all:  # what's left is what matters; --all lists these too
            matched_in[where] = matched_in.get(where, 0) + 1
            continue
        print(f"  {fn['addr']:08X} {fn['size']:6d}  {status:11s} {fn['pretty']}  [{fn['name']}]  {where}")
    if matched_in:
        print("  matched (--all lists them): " + ", ".join(f"{n} in {f}" for f, n in
                                                         sorted(matched_in.items(), key=lambda x: -x[1])))
    print(f"{len(funcs)} functions: {counts['matched']} matched, {counts['candidate']} candidate, "
          f"{counts['nonmatching']} nonmatching, {counts['deferred']} deferred, {counts['todo']} todo")


if __name__ == "__main__":
    main()
