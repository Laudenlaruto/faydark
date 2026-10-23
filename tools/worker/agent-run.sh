#!/bin/sh
# Unattended decompilation runs on the worker host. Cron calls this every few
# minutes; when none is going it starts runs back to back (a new one as soon as
# the previous one ends) for as long as the Claude plan's quota lasts:
#   */10 * * * * /home/lauden/faydark/tools/worker/agent-run.sh
# When a run hits the usage limit ("hit your session limit · resets 3:20am (UTC)")
# the reset time is written to build/.agent.limited-until and no run starts
# before it. `touch build/.agent.pause` stops new runs (rm it to resume),
# e.g. to keep the quota for interactive use.
# Weekly throttle (tools/worker/quota_gate.py): no run starts while the 7-day
# quota is used faster than an even pace (+10%), or above 85%, so the agent
# doesn't burn the week's quota you share with it in two days. Tune with
# WEEKLY_CAP / WEEKLY_MARGIN in the crontab line.
# build/.agent.limited-reason says why the runner is waiting.
#
# A run:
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
LOCK="$ROOT/build/.agent.lock"
UNTIL="$ROOT/build/.agent.limited-until"   # epoch seconds
REASON="$ROOT/build/.agent.limited-reason"
cd "$ROOT" || exit 1

# 0 if the weekly pace allows a run; otherwise record until when and why
weekly_gate() {
  g=$(python3 tools/worker/quota_gate.py "$LOGDIR" 2>/dev/null) || g=ok
  [ "$g" = ok ] && return 0
  echo "${g%% *}" > "$UNTIL"
  echo "${g#* }" > "$REASON"
  return 1
}

# Quiet checks first: cron calls this often, only real runs get a log.
[ -e build/.agent.pause ] && exit 0
if [ -e "$LOCK" ] && kill -0 "$(cat "$LOCK")" 2>/dev/null; then exit 0; fi
[ -s "$UNTIL" ] && [ "$(date +%s)" -lt "$(cat "$UNTIL")" ] && exit 0
grep -Eq '^(todo|wip) ' config/decomp_queue.txt || exit 0
weekly_gate || exit 0
rm -f "$REASON"
echo $$ > "$LOCK"
trap 'rm -f "$LOCK"' EXIT
mkdir -p "$LOGDIR"

# "...limit · resets 3:20am (UTC)" / "resets Oct 25, 3am (UTC)" -> epoch of the
# next such time (+2 min margin); an hour from now if it can't be read.
limit_until() {
  # exact: the stream's rate_limit_event for the window that refused the run
  t=$(python3 -c '
import json, sys
t = None
for l in open(sys.argv[1], errors="replace"):
    try: e = json.loads(l)
    except ValueError: continue
    i = e.get("rate_limit_info") or {}
    if e.get("type") == "rate_limit_event" and i.get("status") not in (None, "allowed") and i.get("resetsAt"):
        t = i["resetsAt"]
print(t or "")' "$LOG.jsonl" 2>/dev/null)
  if [ -n "$t" ] && [ "$t" -gt "$(date +%s)" ]; then echo $((t + 120)); return; fi
  # fallback: the text of the message
  when=$(grep -ho 'hit your [a-z ]*limit[^"\\]*resets [^"\\]*' "$LOG.jsonl" | tail -1 | sed 's/.*resets //')
  tz=$(echo "$when" | sed -n 's/.*(\(.*\)).*/\1/p')
  when=$(echo "$when" | sed 's/ *(.*//; s/,//g')
  t=$(TZ="${tz:-UTC}" date -d "$when" +%s 2>/dev/null) || t=""
  now=$(date +%s)
  if [ -z "$t" ]; then t=$((now + 3600)); fi
  while [ "$t" -le "$now" ]; do t=$((t + 86400)); done   # "3:20am" already passed today
  echo $((t + 120))
}

# Outcome of the run from its event stream: ok | error | none (no result at all)
run_result() {
  python3 -c '
import json, sys
r = "none"
for l in open(sys.argv[1], errors="replace"):
    try: e = json.loads(l)
    except ValueError: continue
    if e.get("type") == "result":
        r = "error" if e.get("is_error") or e.get("subtype") != "success" else "ok"
print(r)' "$LOG.jsonl" 2>/dev/null || echo none
}

# One run; returns 0 when another run should follow right away.
one_run() {
  LOG="$LOGDIR/$(date +%Y%m%d-%H%M).log"
  START=$(date +%s)
  DEADLINE=$(date -u -d "@$((START + 80 * 60))" +%H:%M)
{
  echo "== $(date) pull"
  # rebase so commits left by an earlier run whose push failed are kept
  git pull --rebase -q || { git rebase --abort 2>/dev/null; echo "pull failed: uncommitted changes or a rebase conflict, stopping"; return 1; }
  BEFORE=$(git rev-parse HEAD)
  echo "== $(date) agent (deadline $DEADLINE UTC)"
  timeout 100m docker run --rm --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" \
    --user "$(id -u):$(id -g)" -e HOME="$AGENT_HOME" \
    -e GIT_AUTHOR_NAME="$(git config user.name)" -e GIT_AUTHOR_EMAIL="$(git config user.email)" \
    -e GIT_COMMITTER_NAME="$(git config user.name)" -e GIT_COMMITTER_EMAIL="$(git config user.email)" \
    -v "$AGENT_HOME:$AGENT_HOME" -v "$ROOT:$ROOT" -w "$ROOT" faydark-agent \
    claude -p "$(sed "s/{{START}}/$(date -u -d "@$START" +%H:%M)/g; s/{{DEADLINE}}/$DEADLINE/g" tools/worker/agent-prompt.md)" --model "${AGENT_MODEL:-sonnet}" \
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
  git pull --rebase -q || { git rebase --abort 2>/dev/null; echo "rebase onto origin/main failed; commits stay local"; return 1; }
  git push -q && echo "pushed $(git log --oneline -1)"

  # what next: another run right away, or wait
  result=$(run_result)
  made=$(git rev-list --count --since="@$START" "$BEFORE..HEAD" 2>/dev/null || echo 0)
  if grep -q 'hit your [a-z ]*limit' "$LOG.jsonl"; then
    limit_until > "$UNTIL"
    echo "usage limit (5-hour window)" > "$REASON"
    echo "usage limit reached; next run after $(date -d "@$(cat "$UNTIL")")"
    return 1
  elif [ "$result" != ok ]; then
    # login, network, crash...: don't retry every 10 minutes
    echo $(($(date +%s) + 3600)) > "$UNTIL"
    echo "last run failed ($result)" > "$REASON"
    echo "run failed (result: $result); next attempt after $(date -d "@$(cat "$UNTIL")")"
    return 1
  elif [ "$made" -eq 0 ] && [ $(($(date +%s) - START)) -lt 900 ]; then
    # finished quickly without committing anything: likely nothing it can do now
    echo $(($(date +%s) + 3600)) > "$UNTIL"
    echo "last run was short and committed nothing" > "$REASON"
    echo "short run with no commit; next attempt after $(date -d "@$(cat "$UNTIL")")"
    return 1
  fi
  [ -e build/.agent.pause ] && { echo "paused; stopping"; return 1; }
  grep -Eq '^(todo|wip) ' config/decomp_queue.txt || { echo "queue empty; stopping"; return 1; }
  echo "== $(date) next run follows"
  return 0
} >> "$LOG" 2>&1
}

while one_run; do
  if ! weekly_gate; then
    echo "weekly throttle: $(cat "$REASON"); next run after $(date -d "@$(cat "$UNTIL")")" >> "$LOG"
    break
  fi
  sleep 60   # log files are named by the minute
done
