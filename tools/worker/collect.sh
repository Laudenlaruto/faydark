#!/bin/sh
# From the Mac: fetch the worker's permuter results into build/permute/.
#   tools/worker/collect.sh      -> prints exact matches found (score 0)
HOST=${WORKER_HOST:-nyx}
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "$ROOT/build/permute"
scp -q "$HOST:faydark/build/permute/summary.json" "$ROOT/build/permute/summary.json" 2>/dev/null || { echo "no results yet"; exit 0; }
python3 - "$ROOT" "$HOST" <<'PY'
import json, subprocess, sys, pathlib
root, host = pathlib.Path(sys.argv[1]), sys.argv[2]
s = json.loads((root / "build/permute/summary.json").read_text())
for sym, e in sorted(s.items()):
    print(f"{sym:40} best={e.get('best')}  {e['src']}")
    if e.get("best") == 0:
        dst = root / "build/permute" / sym
        dst.mkdir(parents=True, exist_ok=True)
        subprocess.run(["scp", "-q", f"{host}:faydark/build/permute/{sym}/MATCH.c", str(dst / "MATCH.c")])
        print(f"   MATCH -> build/permute/{sym}/MATCH.c")
PY
