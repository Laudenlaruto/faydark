#!/usr/bin/env python3
"""Weekly quota throttle for the unattended agent runs.

    python3 tools/worker/quota_gate.py build/agent-logs
    -> "ok", or "<epoch> <reason>": don't start a run before <epoch>

The plan's 7-day window is shared with interactive use, so the agent spreads
it over the week instead of burning it in two days: a run may start only while
    7-day utilization <= min(WEEKLY_CAP, fraction of the week elapsed + WEEKLY_MARGIN)
(defaults 0.90 and 0.25, from the environment), and not while the 5-hour
window is within START_HEADROOM (0.20) of SESSION_CAP (0.80): session_watch.py
stops runs at the cap, so a run started with less room would barely get going. Utilization comes from the newest `rate_limit_event` in the
agents' event streams, i.e. as of the last run.
"""

from __future__ import annotations

import json
import os
import sys
import time
from pathlib import Path

WEEK = 7 * 86400
CAP = float(os.environ.get("WEEKLY_CAP", "0.90"))
MARGIN = float(os.environ.get("WEEKLY_MARGIN", "0.25"))
SESSION_CAP = float(os.environ.get("SESSION_CAP", "0.80"))
START_HEADROOM = float(os.environ.get("START_HEADROOM", "0.20"))


def latest_window(logdir: Path, name: str = "seven_day"):
    """(utilization, resetsAt) of a quota window, from the newest event stream that has one."""
    for p in sorted(logdir.glob("*.jsonl"), key=lambda p: p.stat().st_mtime, reverse=True)[:10]:
        last = None
        for line in open(p, errors="replace"):
            if '"rate_limit_event"' not in line:
                continue
            try:
                w = json.loads(line)["rate_limit_info"]["unifiedWindows"][name]
                last = (float(w["utilization"]), int(w["resetsAt"]))
            except (ValueError, KeyError, TypeError):
                continue
        if last:
            return last
    return None


def gate(logdir: Path, now: float | None = None) -> str:
    now = time.time() if now is None else now
    session = latest_window(logdir, "five_hour")
    if session and session[0] >= SESSION_CAP - START_HEADROOM and session[1] > now:
        return (f"{session[1] + 120} 5-hour window at {session[0]:.0%}, too close to the {SESSION_CAP:.0%} cap"
                " for a new run: waiting for the reset")
    week = latest_window(logdir)
    if week is None:
        return "ok"
    used, reset = week
    if reset <= now:
        return "ok"  # that window is over; the next run measures the new one
    start = reset - WEEK
    elapsed = (now - start) / WEEK
    allowed = min(CAP, elapsed + MARGIN)
    if used <= allowed:
        return "ok"
    if used >= CAP:
        until, why = reset, f"weekly quota at {used:.0%}, cap {CAP:.0%}: waiting for the weekly reset"
    else:
        until = start + (used - MARGIN) * WEEK  # when the even pace catches up
        why = f"weekly quota at {used:.0%}, ahead of pace ({allowed:.0%} allowed now)"
    return f"{int(max(until, now + 600))} {why}"


if __name__ == "__main__":
    print(gate(Path(sys.argv[1] if len(sys.argv) > 1 else "build/agent-logs")))
