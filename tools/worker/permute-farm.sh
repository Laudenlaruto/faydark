#!/bin/sh
# Cron entry for the permuter farm (tools/worker/permute_farm.py):
#   5-59/10 * * * * /home/lauden/faydark/tools/worker/permute-farm.sh
# Runs a round only while the agent is idle and no other round is going; the round
# stops by itself when the agent could start. Clean exact matches it applies are
# committed in the container (your git identity) and pushed from here.
# `touch build/.farm.pause` stops it.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
cd "$ROOT" || exit 1
LOCK="$ROOT/build/.farm.lock"
[ -e build/.farm.pause ] && exit 0
if [ -e build/.agent.lock ] && kill -0 "$(cat build/.agent.lock)" 2>/dev/null; then exit 0; fi
if [ -e "$LOCK" ] && kill -0 "$(cat "$LOCK")" 2>/dev/null; then exit 0; fi
echo $$ > "$LOCK"
trap 'rm -f "$LOCK"' EXIT
mkdir -p build/permute-farm
docker run --rm --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" --user "$(id -u):$(id -g)" \
  -e HOME="$ROOT/build/home" \
  -e GIT_AUTHOR_NAME="$(git config user.name)" -e GIT_AUTHOR_EMAIL="$(git config user.email)" \
  -e GIT_COMMITTER_NAME="$(git config user.name)" -e GIT_COMMITTER_EMAIL="$(git config user.email)" \
  -v "$ROOT:$ROOT" -w "$ROOT" faydark-worker \
  .venv/bin/python tools/worker/permute_farm.py --budget 50 --per-function 10 -j 16 >> build/permute-farm/farm.log 2>&1
# a round interrupted while applying a match could leave edits: the agent never has
# work in progress while the farm runs (its leftovers are committed or saved as a
# patch when its run ends), so put the tree back
if [ -n "$(git status --porcelain -- src config)" ]; then
  git checkout -q -- src config && git clean -fdq -- src
  echo "$(date) discarded uncommitted farm edits" >> build/permute-farm/farm.log
fi
# push what the round committed
if [ -n "$(git log --oneline @{u}..HEAD 2>/dev/null)" ]; then
  { git pull --rebase -q && git push -q && echo "$(date) pushed $(git log --oneline -1)"; } >> build/permute-farm/farm.log 2>&1 \
    || { git rebase --abort 2>/dev/null; echo "$(date) push failed; commits stay local" >> build/permute-farm/farm.log; }
fi
