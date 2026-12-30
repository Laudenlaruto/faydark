#!/usr/bin/env python3
"""What the interactive session's workers and landings are doing, for the dashboard.

    python3 tools/worker/interactive_status.py ~/faydark/build/interactive.json [--loop 20]

Reads build/interactive-workers.json beside the output file, a list of
    {"name": ..., "area": ..., "dir": working copy, "list": [files with "symbol file" lines], "state": optional text,
     "watch": optional folders of the working copy (patterns) whose changes count as activity}
and writes the file the dashboard shows: per worker the functions it has noted that are not on main yet, and when it last changed a file; and the
landings that run or wait. Runs on the host (the dashboard's container sees neither the working copies nor the host's processes). With --loop it
repeats every so many seconds until the workers file is removed.
"""

from __future__ import annotations

import json
import os
import sys
import time
from pathlib import Path


def newest(top: Path, watch=()) -> float:
    """Time of the newest change in the working copy's sources and notes, or in the folders `watch` names."""
    t = 0.0
    for d in ([d for w in watch for d in top.glob(w)] or [top / "src", top / "build" / "t" / "handover"]):
        for root, _, files in os.walk(d):
            for f in files:
                try:
                    t = max(t, os.stat(os.path.join(root, f)).st_mtime)
                except OSError:
                    pass
    return t


def landings() -> list[dict]:
    """The landing scripts that run now (qland.sh, fin*.sh) or wait for one (after.sh)."""
    out = {}
    for p in Path("/proc").glob("[0-9]*/cmdline"):
        try:
            a = p.read_bytes().decode(errors="replace").split("\0")
        except OSError:
            continue
        if len(a) < 3 or a[0] != "bash":
            continue
        script = a[1].rsplit("/", 1)[-1]
        if script == "after.sh" and len(a) > 3:
            out.setdefault(a[3], "waiting")
        elif script in ("qland.sh", "fin2.sh", "fin3.sh"):
            out[a[2]] = "building"
    return [{"title": t, "state": s} for t, s in sorted(out.items(), key=lambda x: x[1])]


def snapshot(out: Path) -> dict:
    listed = {l.split()[0] for l in (out.parent.parent / "config" / "decompiled.txt").read_text().splitlines() if l.strip()}
    rows = []
    for w in json.loads((out.parent / "interactive-workers.json").read_text()):
        top, noted = Path(w["dir"]).expanduser(), set()
        for f in w["list"]:
            try:
                noted |= {l.split()[0] for l in (top / f).read_text().splitlines() if l.strip() and not l.startswith("#")}
            except OSError:
                pass
        rows.append({"name": w["name"], "area": w["area"], "state": w.get("state"), "noted": len(noted - listed), "last": newest(top, w.get("watch", ()))})
    return {"updated": time.time(), "workers": rows, "landings": landings()}


def main() -> None:
    out = Path(sys.argv[1]).expanduser()
    every = float(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[2] == "--loop" else 0
    while (out.parent / "interactive-workers.json").exists():
        try:
            tmp = out.with_suffix(".tmp")
            tmp.write_text(json.dumps(snapshot(out)))
            tmp.replace(out)
        except (OSError, ValueError, KeyError) as e:
            print(time.strftime("%F %T"), e, file=sys.stderr, flush=True)
        if not every:
            break
        time.sleep(every)


if __name__ == "__main__":
    main()
