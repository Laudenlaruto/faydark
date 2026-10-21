#!/usr/bin/env python3
"""Turn `claude -p --output-format stream-json --verbose` into a readable live log.

    claude ... | python3 -u tools/worker/stream_fmt.py

One line per event: the agent's notes, each tool call (command / file), errors,
and the final result with cost and duration.
"""

import json
import sys
import time


def short(s, n=160):
    s = " ".join(str(s).split())
    return s if len(s) <= n else s[: n - 1] + "…"


def tool_line(name, inp):
    if name == "Bash":
        return f"→ Bash: {short(inp.get('command', ''))}"
    if name in ("Edit", "Write", "Read"):
        return f"→ {name}: {inp.get('file_path', '')}"
    if name in ("Grep", "Glob"):
        return f"→ {name}: {short(inp.get('pattern', ''))} {inp.get('path', '')}"
    return f"→ {name}: {short(json.dumps(inp))}"


def main():
    for raw in sys.stdin:
        raw = raw.strip()
        if not raw:
            continue
        try:
            ev = json.loads(raw)
        except json.JSONDecodeError:
            print(raw, flush=True)
            continue
        t = time.strftime("%H:%M:%S")
        kind = ev.get("type")
        if kind == "system" and ev.get("subtype") == "init":
            print(f"{t} session start (model {ev.get('model')})", flush=True)
        elif kind == "assistant":
            for block in ev.get("message", {}).get("content", []):
                if block.get("type") == "text" and block.get("text", "").strip():
                    print(f"{t} {short(block['text'], 300)}", flush=True)
                elif block.get("type") == "tool_use":
                    print(f"{t} {tool_line(block.get('name'), block.get('input', {}))}", flush=True)
        elif kind == "user":
            for block in ev.get("message", {}).get("content", []) if isinstance(ev.get("message", {}).get("content"), list) else []:
                if block.get("type") == "tool_result" and block.get("is_error"):
                    content = block.get("content")
                    if isinstance(content, list):
                        content = " ".join(c.get("text", "") for c in content if isinstance(c, dict))
                    print(f"{t}   ✗ {short(content, 200)}", flush=True)
        elif kind == "result":
            secs = (ev.get("duration_ms") or 0) / 1000
            cost = ev.get("total_cost_usd")
            print(f"{t} == result ({ev.get('subtype')}, {secs / 60:.1f} min"
                  + (f", ${cost:.2f}" if cost is not None else "") + ")", flush=True)
            if ev.get("result"):
                print(ev["result"], flush=True)


if __name__ == "__main__":
    main()
