#!/usr/bin/env python3
"""How far the merging of the duplicate classes is, for the port's dashboard (/port).

    python3 pc/dashboard/port_status.py ~/faydark/build/port.json [--loop 120]

Runs on the host, which sees the working copies. Reads build/port-workers.json beside the output file, a list of
    {"name": ..., "area": ..., "dir": working copy, "part": its name in build/parts.json of that copy}
and counts how many copies of a shared class the .cpp files of each part held at the start (build/dups.json) and hold now.
"""

from __future__ import annotations

import json
import os
import re
import sys
import time
from pathlib import Path

CLASS = re.compile(r"^(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{", re.M)


def count(w: dict) -> dict:
    top = Path(w["dir"]).expanduser()
    files = set(json.loads((top / "build" / "parts.json").read_text())[w["part"]])
    shared, start = {}, 0
    for name, places in json.loads((top / "build" / "start.json").read_text()).items():
        for file in {p[0] for p in places} & files:
            shared.setdefault(file, set()).add(name)
            start += 1
    left, last = 0, 0.0
    for file, names in shared.items():
        try:
            text = (top / file).read_text(errors="replace")
        except OSError:
            continue
        left += len(names & set(CLASS.findall(text)))
        last = max(last, os.stat(top / file).st_mtime)
    return {"name": w["name"], "area": w["area"], "files": len(files), "start": start, "left": left, "last": last, "state": w.get("state")}


def main() -> None:
    out = Path(sys.argv[1]).expanduser()
    every = float(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[2] == "--loop" else 0
    workers = out.parent / "port-workers.json"
    while workers.exists():
        try:
            tmp = out.with_suffix(".tmp")
            tmp.write_text(json.dumps({"updated": time.time(), "parts": [count(w) for w in json.loads(workers.read_text())]}))
            tmp.replace(out)
        except (OSError, ValueError, KeyError) as e:
            print(time.strftime("%F %T"), repr(e), file=sys.stderr, flush=True)
        if not every:
            break
        time.sleep(every)


if __name__ == "__main__":
    main()
