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
# The agent's next tick would start a run: leave it the machine. A round takes minutes to get going (ranking
# the drafts) and holds the farm lock meanwhile, so checking only inside the round starved the agent: every
# agent tick found the lock held, every farm tick started a round that then stopped for the agent.
if python3 -c 'import sys; sys.path[:0] = ["tools/worker", "tools"]; import permute_farm as p; sys.exit(0 if p.agent_could_start() else 1)' 2>/dev/null; then
  exit 0
fi
# someone (you, or an agent's leftovers) has uncommitted work in the tree: stay out of it
[ -n "$(git status --porcelain -- src config)" ] && exit 0
echo $$ > "$LOCK"
trap 'rm -f "$LOCK"' EXIT
mkdir -p build/permute-farm
# a few minutes of checking new upstream references with our toolchain (verdicts cached in build/upstream-verify,
# read by tools/upstream_candidates.py to rank the agent's candidates); writes nothing outside build/
if [ -d build/upstream/.git ]; then
  timeout 900 tools/worker/run.sh .venv/bin/python tools/upstream_verify.py build/upstream --minutes 3 \
    < /dev/null > build/upstream-verify.log 2>&1
fi
docker run --rm --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" --user "$(id -u):$(id -g)" \
  -e HOME="$ROOT/build/home" \
  -e GIT_AUTHOR_NAME="$(git config user.name)" -e GIT_AUTHOR_EMAIL="$(git config user.email)" \
  -e GIT_COMMITTER_NAME="$(git config user.name)" -e GIT_COMMITTER_EMAIL="$(git config user.email)" \
  -v "$ROOT:$ROOT" -w "$ROOT" faydark-worker \
  .venv/bin/python tools/worker/permute_farm.py --budget 50 --per-function 10 -j 16 >> build/permute-farm/farm.log 2>&1
# a round interrupted while applying a match can leave its edit behind. The round
# started on a clean tree, but someone may have started editing since (touching
# build/.farm.pause stops the round between functions): then save the changes as a
# patch and leave the tree alone. Untracked files are never removed: the farm only
# edits tracked ones.
if [ -n "$(git status --porcelain -uno -- src config)" ]; then
  if [ -e build/.farm.pause ]; then
    PATCH="build/permute-farm/leftover-$(date +%Y%m%d-%H%M%S).patch"
    git diff -- src config > "$PATCH"
    echo "$(date) paused with uncommitted edits: saved $PATCH, tree left as is" >> build/permute-farm/farm.log
    exit 0
  fi
  git diff -- src config > "build/permute-farm/discarded-$(date +%Y%m%d-%H%M%S).patch"
  git checkout -q -- src config
  echo "$(date) put back uncommitted edits (saved as a patch in build/permute-farm)" >> build/permute-farm/farm.log
fi
# push what the round committed
if [ -n "$(git log --oneline @{u}..HEAD 2>/dev/null)" ]; then
  { git pull --rebase -q && git push -q && echo "$(date) pushed $(git log --oneline -1)"; } >> build/permute-farm/farm.log 2>&1 \
    || { git rebase --abort 2>/dev/null; echo "$(date) push failed; commits stay local" >> build/permute-farm/farm.log; }
fi
