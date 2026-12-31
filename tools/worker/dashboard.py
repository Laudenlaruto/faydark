#!/usr/bin/env python3
"""The two read-only web pages on the server: the decompilation (/) and the port to the Mac (/port).

    .venv/bin/python tools/worker/dashboard.py [--port 8765]

It never writes to the repo. / shows tools/worker/dashboard.html with /api/status: the numbers from config/decompiled.txt, their history from git,
the areas of docs/remaining.md, what is being worked on (build/interactive.json) and the latest commits. /port: see port() and pc/dashboard/.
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
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from elftools.elf.elffile import ELFFile  # noqa: E402

ORIG = ROOT / "iso" / "SLUS_205.65"
INTERACTIVE = ROOT / "build" / "interactive.json"  # tools/worker/interactive_status.py
HTML = Path(__file__).with_name("dashboard.html")
# the game's code: .text and the contiguous code block of .srs (as tools/progress.py)
CODE_RANGES = [(0x100000, 0x31B510), (0x01000000, 0x0118E53C)]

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
    """{area: {name: size}} of every function of config/symbol_addrs.txt."""
    symbols, smap, listed = ROOT / "config" / "symbol_addrs.txt", ROOT / "build" / "symbol_map.json", ROOT / "config" / "decompiled.txt"
    def load():
        labels = {}
        if smap.exists():
            for f in json.loads(smap.read_text())["files"]:
                for fn in f["functions"]:
                    a = fn["addr"] if isinstance(fn["addr"], int) else int(fn["addr"], 16)
                    labels[a] = f["subsystem"]
        source = {p[0]: p[1] for p in (l.split() for l in listed.read_text(errors="replace").splitlines()) if len(p) > 1 and not p[0].startswith("#")}
        out = {}
        for m in re.finditer(r"(?m)^(\S+) = 0x(\w+); // type:func size:0x(\w+)", symbols.read_text(errors="replace")):
            name, a = m[1], int(m[2], 16)
            area = area_of(name, a, source.get(name), labels.get(a, "Game code")).split(" (")[0]     # "Sound", not "Sound" and "Sound (...)"
            out.setdefault(area, {})[name] = int(m[3], 16)
        return out
    return cached("subsystems", (mtime(symbols), mtime(smap), mtime(listed)), load)

# why a run stopped before the agent started (first match wins)


def interactive():
    """Workers and landings of the interactive session, or None when none of it was reported in the last day."""
    try:
        d = json.loads(INTERACTIVE.read_text())
        return d if time.time() - d["updated"] < 86400 else None
    except (OSError, ValueError, KeyError):
        return None


def status():
    with _busy:
        return build_status()


def remaining(done: set) -> list[dict]:
    """The table of docs/remaining.md, one row per area, with the share done counted live. An area the file does not list gets a bare row."""
    subs = subsystems()
    rows = []
    for l in (ROOT / "docs" / "remaining.md").read_text().splitlines():
        cells = [c.strip() for c in l.strip().strip("|").split("|")]
        if not l.startswith("|") or len(cells) < 3 or cells[0] == "Area" or set(cells[0]) <= set("-: "):
            continue
        rows.append({"area": cells[0], "subsystem": next((k for k in subs if k.startswith(cells[1])), cells[1]), "left": cells[2]})
    rows += [{"area": k, "subsystem": k, "left": ""} for k in subs if k not in {r["subsystem"] for r in rows}]
    for r in rows:
        f = subs.get(r["subsystem"], {})
        r.update(functions=len(f), done_functions=sum(1 for n in f if n in done), bytes=sum(f.values()), done_bytes=sum(z for n, z in f.items() if n in done))
    return rows


def build_status() -> dict:
    head = git("rev-parse", "HEAD").strip()
    inferred = inferred_functions()
    done = set(parse_decompiled((ROOT / "config" / "decompiled.txt").read_text())) - inferred
    index = code_index()
    return {
        "now": time.time(), "head": head[:7],
        "progress": {**tally(done), "inferred": len(inferred), "all_functions": all_functions(), "total_bytes": sum(index[1].values()), "total_other_bytes": sum(index[2].values())},
        "history": progress_history(head),
        "interactive": interactive(),
        "remaining": remaining(done),
        "commits": [dict(zip(("commit", "t", "subject"), l.split("\t", 2))) for l in git("log", "-10", "--format=%h%x09%ct%x09%s").splitlines()],
    }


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
        try:
            if u.path == "/":
                self.send(200, HTML.read_bytes(), "text/html; charset=utf-8")
            elif u.path == "/api/status":
                self.send(200, json.dumps(status()).encode(), "application/json")
            elif u.path in ("/port", "/port/"):
                self.send(200, (ROOT / "pc" / "dashboard" / "index.html").read_bytes(), "text/html; charset=utf-8")
            elif u.path == "/api/port":
                self.send(200, json.dumps(port()).encode(), "application/json")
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
