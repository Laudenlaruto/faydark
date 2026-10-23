#!/usr/bin/env python3
"""Stop an agent run before it uses up the 5-hour window.

    python3 tools/worker/session_watch.py <run.log.jsonl> <container> <marker file>

Follows the run's event stream. When a `rate_limit_event` shows the 5-hour
window at SESSION_CAP (default 0.80) or more, it writes the window's reset time
(epoch) to <marker file> and stops <container>; the runner then saves the run's
work and waits for the reset. The window is shared with interactive use, so
the rest of it stays available to the person.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path

CAP = float(os.environ.get("SESSION_CAP", "0.80"))


def main():
    stream, container, marker = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
    while not stream.exists():
        time.sleep(2)
    with open(stream, errors="replace") as f:
        buf = ""
        while True:
            chunk = f.read()
            if not chunk:
                time.sleep(5)
                continue
            buf += chunk
            *lines, buf = buf.split("\n")
            for line in lines:
                if '"rate_limit_event"' not in line:
                    continue
                try:
                    w = json.loads(line)["rate_limit_info"]["unifiedWindows"]["five_hour"]
                    used, reset = float(w["utilization"]), int(w["resetsAt"])
                except (ValueError, KeyError, TypeError):
                    continue
                if used >= CAP and reset > time.time():
                    marker.write_text(f"{reset} {used:.2f}\n")
                    print(f"5-hour window at {used:.0%} (cap {CAP:.0%}): stopping the run", flush=True)
                    subprocess.run(["docker", "stop", "-t", "30", container], capture_output=True)
                    return


if __name__ == "__main__":
    main()
