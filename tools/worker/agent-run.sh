#!/bin/sh
# One unattended decompilation run on the worker host (cron calls this).
#  1. pull the latest main (host git: has the GitHub key)
#  2. run Claude Code headless inside the capped container on
#     tools/worker/agent-prompt.md, restricted by tools/worker/agent-settings.json
#     (allowlist: editing src/config/docs, the project's own tools, local git commit;
#     no push, no network tools, no edits to tools/)
#  3. push what it committed, from the host
# The agent sees only the repo and its own $HOME; it never gets SSH keys.
# Live view on the host:  tail -f "$(ls -t ~/faydark/build/agent-logs/*.log | head -1)"
# (the raw event stream is kept next to it as *.log.jsonl)
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
AGENT_HOME=${AGENT_HOME:-$HOME/faydark-agent}
LOGDIR="$ROOT/build/agent-logs"
mkdir -p "$LOGDIR"
LOG="$LOGDIR/$(date +%Y%m%d-%H%M).log"
LOCK="$ROOT/build/.agent.lock"
cd "$ROOT" || exit 1

if [ -e "$LOCK" ] && kill -0 "$(cat "$LOCK")" 2>/dev/null; then echo "previous run still going" >> "$LOG"; exit 0; fi
echo $$ > "$LOCK"
trap 'rm -f "$LOCK"' EXIT

{
  echo "== $(date) pull"
  # rebase so commits left by an earlier run whose push failed are kept
  git pull --rebase -q || { git rebase --abort 2>/dev/null; echo "pull failed: uncommitted changes or a rebase conflict, stopping"; exit 1; }
  echo "== $(date) agent"
  timeout 100m docker run --rm --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" \
    --user "$(id -u):$(id -g)" -e HOME="$AGENT_HOME" \
    -e GIT_AUTHOR_NAME="$(git config user.name)" -e GIT_AUTHOR_EMAIL="$(git config user.email)" \
    -e GIT_COMMITTER_NAME="$(git config user.name)" -e GIT_COMMITTER_EMAIL="$(git config user.email)" \
    -v "$AGENT_HOME:$AGENT_HOME" -v "$ROOT:$ROOT" -w "$ROOT" faydark-agent \
    claude -p "$(cat tools/worker/agent-prompt.md)" --model "${AGENT_MODEL:-sonnet}" \
      --settings tools/worker/agent-settings.json --output-format stream-json --verbose \
    | tee "$LOG.jsonl" | python3 -u tools/worker/stream_fmt.py
  echo "== $(date) agent finished"
  if [ -n "$(git status --porcelain -- src config docs)" ]; then
    # Interrupted run (usage limit, timeout...): keep its work if it verifies.
    echo "uncommitted changes left by the agent:"; git status --short
    if docker run --rm --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" --user "$(id -u):$(id -g)" \
         -e HOME="$ROOT/build/home" -v "$ROOT:$ROOT" -w "$ROOT" faydark-worker sh -c \
         '.venv/bin/python tools/fence_unlisted.py && .venv/bin/python configure.py --split > build/configure.log 2>&1 && .venv/bin/ninja 2>&1 | tail -1' \
         | grep -q '^OK:'; then
      git add -A src config docs
      git commit -q -m "Commit work the agent left uncommitted (build verified)

Co-Authored-By: Claude <noreply@anthropic.com>" && echo "auto-saved: build matches"
    else
      git stash push -u -q -m "agent-run $(date +%Y%m%d-%H%M): unverified leftovers" -- src config docs
      echo "leftovers did not verify; stashed (git stash list)"
      docker run --rm --user "$(id -u):$(id -g)" -e HOME="$ROOT/build/home" -v "$ROOT:$ROOT" -w "$ROOT" \
        faydark-worker sh -c '.venv/bin/python configure.py --split > build/configure.log 2>&1'
    fi
  fi
  echo "== $(date) push"
  git pull --rebase -q || { git rebase --abort 2>/dev/null; echo "rebase onto origin/main failed; commits stay local"; exit 1; }
  git push -q && echo "pushed $(git log --oneline -1)"
} >> "$LOG" 2>&1
