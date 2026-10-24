#!/bin/sh
# Cron entry for the permuter farm (tools/worker/permute_farm.py):
#   */10 * * * * /home/lauden/faydark/tools/worker/permute-farm.sh
# Runs a round only while the agent is idle (waiting for its quota) and no other
# round is going; `touch build/.farm.pause` stops it. Uses the worker container.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
cd "$ROOT" || exit 1
LOCK="$ROOT/build/.farm.lock"
[ -e build/.farm.pause ] && exit 0
if [ -e build/.agent.lock ] && kill -0 "$(cat build/.agent.lock)" 2>/dev/null; then exit 0; fi
if [ -e "$LOCK" ] && kill -0 "$(cat "$LOCK")" 2>/dev/null; then exit 0; fi
echo $$ > "$LOCK"
trap 'rm -f "$LOCK"' EXIT
mkdir -p build/permute-farm
tools/worker/run.sh .venv/bin/python tools/worker/permute_farm.py --budget 50 --per-function 10 -j 16 \
  >> build/permute-farm/farm.log 2>&1
