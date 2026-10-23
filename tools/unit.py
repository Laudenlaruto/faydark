#!/usr/bin/env python3
"""List a unit's functions and how far each one is.

    tools/unit.py main/Creature      # one unit (as named in config/decomp_queue.txt)
    tools/unit.py                    # the unit to work on: first `wip`, else first `todo`

Per function, in address order: matched (in config/decompiled.txt, with its
file), candidate (an AI model matched it through the n8n pipeline: the code is in
build/candidates/matched/, to integrate), nonmatching (inside `#ifdef NONMATCHING`
somewhere in src/), or todo.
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


def candidate_file(name: str) -> Path:
    """Where tools/worker/candidates.py saves a matched candidate."""
    return CANDIDATES / f"{re.sub(r'[^\w.]', '_', name)[:120]}.cpp"


def queue_units():
    for line in QUEUE.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            status, unit = line.split()[:2]
            yield status, unit


def nonmatching_names() -> set:
    """Qualified names (e.g. Creature::isEnemy) defined inside #ifdef NONMATCHING."""
    names = set()
    for src in (ROOT / "src").rglob("*.c*"):
        inside = False
        for line in src.read_text(errors="replace").splitlines():
            st = line.strip()
            if st == "#ifdef NONMATCHING":
                inside = True
            elif st.startswith("#endif"):
                inside = False
            elif inside and not st.startswith(("//", "extern", "typedef", "inline")):
                m = re.match(r"[^;/]*?([\w:~]+)\s*\([^;]*$", line)
                if m:
                    names.add(m.group(1))
    return names


def main():
    smap = ROOT / "build" / "symbol_map.json"
    if not smap.exists():
        sys.exit("build/symbol_map.json is missing: run .venv/bin/python tools/symbol_map.py iso/SLUS_205.65")
    files = {f["file"]: f["functions"] for f in json.loads(smap.read_text())["files"]}
    if len(sys.argv) > 1:
        unit = sys.argv[1]
    else:
        units = list(queue_units())
        unit = next((u for s, u in units if s == "wip"), None) or next((u for s, u in units if s == "todo"), None)
        if unit is None:
            sys.exit("queue empty")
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

    counts = {"matched": 0, "candidate": 0, "nonmatching": 0, "todo": 0}
    print(f"{unit}")
    for fn in sorted(funcs, key=lambda f: f["addr"]):
        qual = fn["pretty"].split("(")[0]
        if fn["name"] in done:
            status, where = "matched", done[fn["name"]]
        elif candidate_file(fn["name"]).exists():
            status, where = "candidate", str(candidate_file(fn["name"]).relative_to(ROOT))
        elif qual in drafts:
            status, where = "nonmatching", ""
        else:
            status, where = "todo", ""
        counts[status] += 1
        print(f"  {fn['addr']:08X} {fn['size']:6d}  {status:11s} {fn['pretty']}  [{fn['name']}]  {where}")
    print(f"{len(funcs)} functions: {counts['matched']} matched, {counts['candidate']} candidate, "
          f"{counts['nonmatching']} nonmatching, {counts['todo']} todo")


if __name__ == "__main__":
    main()
