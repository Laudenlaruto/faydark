#!/bin/sh
# Unattended decompilation runs on the worker host. Cron calls this every few
# minutes; when none is going it starts runs back to back (a new one as soon as
# the previous one ends) for as long as the Claude plan's quota lasts:
#   */10 * * * * /home/lauden/faydark/tools/worker/agent-run.sh
# When a run hits the usage limit ("hit your session limit · resets 3:20am (UTC)")
# the reset time is written to build/.agent.limited-until and no run starts
# before it. `touch build/.agent.pause` stops new runs (rm it to resume),
# e.g. to keep the quota for interactive use. A pause that ends by itself holds its
# end in epoch seconds: date -d '+30 min' +%s > build/.agent.pause
# 5-hour cap (tools/worker/session_watch.py): a run is stopped when the 5-hour
# window reaches 80% (SESSION_CAP), so it never locks you out of Claude; its
# work is saved and the next run waits for the window's reset.
# Weekly throttle (tools/worker/quota_gate.py): no run starts while the 7-day
# quota is used faster than an even pace (+25%), or above 90%, so the agent
# doesn't burn the week's quota you share with it in two days. Tune with
# WEEKLY_CAP / WEEKLY_MARGIN in the crontab line.
# build/.agent.limited-reason says why the runner is waiting.
#
# A run:
#  1. pull the latest main (host git: has the GitHub key)
#  2. refresh upstream candidate references and promote any exact local drafts
#  3. run Claude Code headless inside the capped container on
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
PAUSE="$ROOT/build/.agent.pause"            # empty: until removed; epoch seconds: until then
CAPPED="$ROOT/build/.agent.capped"          # written by session_watch.py
LEFTOVERS="$ROOT/build/agent-leftovers"     # patches of unverified work from interrupted runs
# what the agent (and the post-run import, which updates the README count) may change; a change left anywhere
# else would make every later pull fail
AGENT_PATHS="src config docs README.md"
CONTAINER=faydark-agent-run
cd "$ROOT" || exit 1

# 0 if the weekly pace allows a run; otherwise record until when and why
weekly_gate() {
  g=$(python3 tools/worker/quota_gate.py "$LOGDIR" 2>/dev/null) || g=ok
  [ "$g" = ok ] && return 0
  echo "${g%% *}" > "$UNTIL"
  echo "${g#* }" > "$REASON"
  return 1
}

# 0 while runs are paused. A pause with an end is removed once it is over; anything but a number in the file counts as no end.
paused() {
  [ -e "$PAUSE" ] || return 1
  p_end=$(cat "$PAUSE" 2>/dev/null)
  case "$p_end" in ''|*[!0-9]*) return 0 ;; esac
  [ "$(date +%s)" -lt "$p_end" ] && return 0
  rm -f "$PAUSE"
  return 1
}

has_work() {
  grep -Eq '^(todo|wip) ' config/decomp_queue.txt ||
    grep -q '^| 1 |' build/upstream-candidates.md 2>/dev/null
}

# Quiet checks first: cron calls this often, only real runs get a log.
paused && exit 0
if [ -e "$LOCK" ] && kill -0 "$(cat "$LOCK")" 2>/dev/null; then exit 0; fi
# a permuter-farm round may be applying a match: it stops by itself when the agent
# could start, so the next tick will find it done
if [ -e build/.farm.lock ] && kill -0 "$(cat build/.farm.lock)" 2>/dev/null; then exit 0; fi
[ -s "$UNTIL" ] && [ "$(date +%s)" -lt "$(cat "$UNTIL")" ] && exit 0
weekly_gate || exit 0
rm -f "$REASON"
echo $$ > "$LOCK"
trap 'rm -f "$LOCK"' EXIT
mkdir -p "$LOGDIR"

refresh_upstream() {
  if ! tools/worker/upstream-sync.sh; then
    echo "upstream refresh failed; using the last generated candidate manifest"
  fi
  if [ -d build/upstream/.git ]; then
    tools/worker/run.sh .venv/bin/python tools/import_upstream.py build/upstream --apply < /dev/null ||
      echo "upstream exact-match import failed; continuing with candidate generation"
    python3 tools/upstream_candidates.py build/upstream ||
      echo "upstream candidate manifest refresh failed"
  fi
}

# Refresh even when both queues are empty so a new upstream match can restart
# the worker after the current candidate set is exhausted.
if ! has_work; then
  tools/worker/upstream-sync.sh ||
    echo "upstream refresh failed while checking an empty queue"
  has_work || exit 0
fi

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

# Work left uncommitted in the agent paths (an interrupted run, or a run whose script was killed
# with the machine): commit it if the build still matches, otherwise keep it as a patch for the
# next run and clean the tree, so the pull never stops on it.
# The allowlist includes shell tools that can write anywhere (sed, cp, redirects): changes to tracked files outside
# the agent's paths (tools/ above all) are saved as a patch and undone, never committed or pushed.
outside_paths() {
  # shellcheck disable=SC2046
  git "$@" -- . $(for p in $AGENT_PATHS; do printf ":(exclude)%s " "$p"; done)
}
drop_outside_changes() {
  [ -n "$(outside_paths diff --name-only HEAD)" ] || return 0
  mkdir -p "$LEFTOVERS"
  patch="$LEFTOVERS/$(basename "$LOG" .log)-outside.patch"
  outside_paths diff HEAD > "$patch"
  echo "changes outside the agent's paths, undone (saved as $patch):"; outside_paths diff --name-only HEAD
  outside_paths checkout -q HEAD
}

save_leftovers() {
  drop_outside_changes
  if [ -n "$(git status --porcelain -- $AGENT_PATHS)" ]; then
    # Interrupted run (usage limit, timeout...): keep its work if it verifies.
    echo "uncommitted changes left by the agent:"; git status --short
    if docker run --rm --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" --user "$(id -u):$(id -g)" \
         -e HOME="$ROOT/build/home" -v "$ROOT:$ROOT" -w "$ROOT" faydark-worker sh -c \
         '.venv/bin/python tools/fence_unlisted.py && .venv/bin/python configure.py --split > build/configure.log 2>&1 && .venv/bin/ninja 2>&1 | tail -1' \
         | grep -q '^OK:'; then
      git add -A $AGENT_PATHS
      git commit -q -m "Commit work the agent left uncommitted (build verified)

Co-Authored-By: Claude <noreply@anthropic.com>" && echo "auto-saved: build matches"
    else
      # keep them as a patch for the next run (which is told about it), then clean the tree
      mkdir -p "$LEFTOVERS"
      patch="$LEFTOVERS/$(basename "$LOG" .log).patch"
      git add -A -N -- $AGENT_PATHS
      git diff -- $AGENT_PATHS > "$patch"
      git reset -q
      git checkout -- $AGENT_PATHS
      git clean -fdq -- $AGENT_PATHS
      echo "build/agent-leftovers/$(basename "$patch")" > "$LEFTOVERS/LATEST"
      echo "leftovers did not verify; saved as $patch for the next run"
      docker run --rm --user "$(id -u):$(id -g)" -e HOME="$ROOT/build/home" -v "$ROOT:$ROOT" -w "$ROOT" \
        faydark-worker sh -c '.venv/bin/python configure.py --split > build/configure.log 2>&1'
    fi
  fi
}

# One agent session in its container; $1 is the prompt, further arguments go to claude (--resume <id>). The event
# stream is appended to $LOG.jsonl, so a resumed session follows the first in the same log.
run_agent() {
  prompt=$1; shift
  left=$((DEADLINE_AT + 20 * 60 - $(date +%s)))
  [ "$left" -gt 60 ] || return 0
  docker rm -f "$CONTAINER" > /dev/null 2>&1
  timeout "$left" docker run --rm --name "$CONTAINER" --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" \
    --user "$(id -u):$(id -g)" -e HOME="$AGENT_HOME" -e PATH="$ROOT/.venv/bin:/usr/local/bin:/usr/bin:/bin" \
    -e GIT_AUTHOR_NAME="$(git config user.name)" -e GIT_AUTHOR_EMAIL="$(git config user.email)" \
    -e GIT_COMMITTER_NAME="$(git config user.name)" -e GIT_COMMITTER_EMAIL="$(git config user.email)" \
    -e CLAUDE_CODE_AUTO_COMPACT_WINDOW="${AGENT_COMPACT_WINDOW:-150000}" \
    -e CLAUDE_CODE_DISABLE_BUNDLED_SKILLS=1 -e CLAUDE_CODE_DISABLE_CRON=1 -e CLAUDE_CODE_DISABLE_ADVISOR_TOOL=1 \
    -e CLAUDE_CODE_DISABLE_WORKFLOWS=1 \
    -v "$AGENT_HOME:$AGENT_HOME" -v "$ROOT:$ROOT" -w "$ROOT" faydark-agent \
    claude -p "$prompt" "$@" --model "${AGENT_MODEL:-sonnet}" \
      --settings tools/worker/agent-settings.json --tools "$AGENT_TOOLS" --output-format stream-json --verbose \
    | tee -a "$LOG.jsonl" | python3 -u tools/worker/stream_fmt.py
}

# A field of the last result event of the run's stream (result text, session_id...)
last_result() {
  python3 -c '
import json, sys
v = ""
for l in open(sys.argv[1], errors="replace"):
    try: e = json.loads(l)
    except ValueError: continue
    if e.get("type") == "result": v = e.get(sys.argv[2]) or ""
print(v)' "$LOG.jsonl" "$1" 2>/dev/null
}

# One run; returns 0 when another run should follow right away.
one_run() {
  LOG="$LOGDIR/$(date +%Y%m%d-%H%M).log"
  START=$(date +%s)
  DEADLINE=$(date -u -d "@$((START + 80 * 60))" +%H:%M)
{
  echo "== $(date) pull"
  # rebase so commits left by an earlier run whose push failed are kept
  git fetch -q || { echo "GitHub unreachable (fetch failed), stopping"; return 1; }
  save_leftovers
  git pull --rebase -q || { git rebase --abort 2>/dev/null; echo "pull failed: uncommitted changes or a rebase conflict, stopping"; return 1; }
  BEFORE=$(git rev-parse HEAD)
  echo "== $(date) refresh upstream candidates"
  refresh_upstream
  if ! has_work; then echo "unit queue and upstream candidate list are empty"; return 1; fi
  NOTE=""
  if [ -s "$LEFTOVERS/LATEST" ]; then
    NOTE="The previous run was interrupted before it could commit everything; its unverified changes are saved in $(cat "$LEFTOVERS/LATEST"). Read that patch first and reuse what's useful (re-check every function with tools/match.py); it is not applied to the tree."
    rm -f "$LEFTOVERS/LATEST"
  fi
  if [ -s "$LEFTOVERS/FAKEMATCH" ]; then
    NOTE="$NOTE${NOTE:+ }Commits of an earlier run were not pushed: they add fake-match constructs (listed in build/agent-leftovers/FAKEMATCH). Before anything else, fix each one (write the literal, drop the volatile view or the asm label) or put its function back in #ifdef NONMATCHING with a // FAKEMATCH: note and take it out of config/decompiled.txt; commit, and check that \`.venv/bin/python tools/fakematch.py --new-since origin/main\` prints \"no new fake-match constructs\"."
  fi
  rm -f "$CAPPED"
  docker rm -f "$CONTAINER" > /dev/null 2>&1
  # Token use (2026-11-28): every API call re-reads the whole conversation, which grew to 300-540k tokens with the
  # 1M window; ~80% of the quota went to those re-reads. The context is compacted at 150k instead (finished
  # functions leave it), and the session carries only the tools the agent uses (it called nothing else in 30 runs)
  # and no bundled skills, cron, advisor or workflows: ~26k fixed tokens on every call before.
  AGENT_TOOLS="Bash,Read,Edit,Write,Grep,Glob,Monitor,TaskStop"
  python3 tools/worker/session_watch.py "$LOG.jsonl" "$CONTAINER" "$CAPPED" &
  WATCH=$!
  echo "== $(date) agent (deadline $DEADLINE UTC)"
  DEADLINE_AT=$((START + 80 * 60))
  : > "$LOG.jsonl"
  run_agent "$(sed "s/{{START}}/$(date -u -d "@$START" +%H:%M)/g; s/{{DEADLINE}}/$DEADLINE/g" tools/worker/agent-prompt.md; [ -n "$NOTE" ] && printf '\n## Leftovers\n%s\n' "$NOTE")"
  # A run that ends itself well before its deadline (it sums up "about an hour remains, next I'll ...") is resumed
  # in the same session, which keeps its context and skips a new run's startup reading (~$1 each time).
  resumes=0
  while [ "$resumes" -lt "${AGENT_RESUMES:-3}" ] && [ ! -s "$CAPPED" ] && [ "$(run_result)" = ok ] \
      && [ $((DEADLINE_AT - $(date +%s))) -gt 900 ] && ! grep -q 'hit your [a-z ]*limit' "$LOG.jsonl" \
      && ! last_result result | grep -q '^DONE:'; do
    session=$(last_result session_id)
    [ -n "$session" ] || break
    resumes=$((resumes + 1))
    echo "== $(date) ended $(( (DEADLINE_AT - $(date +%s)) / 60 )) min before its deadline: resuming the session ($resumes)"
    run_agent "It is $(date -u +%H:%M) UTC and this run's deadline is $DEADLINE UTC, so there is time left: carry on with the queue. Take the next exact upstream reference in build/upstream-candidates.md, then the current unit's next todo function, smallest first, whatever its size: the small ones are mostly done, so large functions are the work now, not a reason to stop. Give each one real work (tools/draft.py, tools/layout.py, tools/match.py) until it matches, or is a 95%+ near miss for the permuter farm, or you are out of ideas; then commit the best draft in #ifdef NONMATCHING with its alignment, and move on. A declaration that breaks the image is not a reason to park a function: move the function the build names out of reach of the headers (docs/matching-notes.md, Header fragility). Write a final message only at the deadline. A denied command is not a blocker: run it in the allowed form your instructions give (such as .venv/bin/ninja). If the unit queue is really empty, or the build is broken and you cannot fix it, reply with exactly one line: DONE: <the reason>." --resume "$session"
  done
  kill "$WATCH" 2>/dev/null
  echo "== $(date) agent finished"
  if [ -d build/upstream/.git ]; then
    tools/worker/run.sh .venv/bin/python tools/import_upstream.py build/upstream --apply < /dev/null ||
      echo "post-agent upstream exact-match import failed"
    python3 tools/upstream_candidates.py build/upstream ||
      echo "post-agent candidate manifest refresh failed"
  fi
  save_leftovers
  # commits of this run that touch files outside the agent's paths stay local, for review
  if [ -n "$(outside_paths diff --name-only "$BEFORE" HEAD)" ]; then
    echo "commits of this run change files outside the agent's paths; not pushed, review them:"
    outside_paths diff --name-only "$BEFORE" HEAD
    echo "agent commits touch files outside its paths: review and push by hand" > "$REASON"
    date -d "+100 years" +%s > "$UNTIL"
    return 1
  fi
  # nothing is pushed while src/ has fake-match constructs that origin/main doesn't (2026-12-17: one run listed 35
  # initRamps written through volatile views); the commits stay local and the next run is told to fix them first
  git fetch -q
  if fake=$(python3 tools/fakematch.py --new-since origin/main 2>&1); then
    rm -f "$LEFTOVERS/FAKEMATCH"
    echo "== $(date) push"
    git pull --rebase -q || { git rebase --abort 2>/dev/null; echo "rebase onto origin/main failed; commits stay local"; return 1; }
    git push -q && echo "pushed $(git log --oneline -1)"
  else
    mkdir -p "$LEFTOVERS"
    printf '%s\n' "$fake" > "$LEFTOVERS/FAKEMATCH"
    echo "== $(date) not pushed: new fake-match constructs since origin/main"
    printf '%s\n' "$fake"
  fi

  # what next: another run right away, or wait
  result=$(run_result)
  made=$(git rev-list --count --since="@$START" "$BEFORE..HEAD" 2>/dev/null || echo 0)
  if [ -s "$CAPPED" ]; then
    echo $(($(cut -d' ' -f1 "$CAPPED") + 120)) > "$UNTIL"
    echo "5-hour window at $(awk '{printf "%d%%", $2 * 100}' "$CAPPED") (cap ${SESSION_CAP:-0.80}): run stopped, waiting for the reset" > "$REASON"
    echo "stopped at the 5-hour cap; next run after $(date -d "@$(cat "$UNTIL")")"
    rm -f "$CAPPED"
    return 1
  elif grep -q 'hit your [a-z ]*limit' "$LOG.jsonl"; then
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
  paused && { echo "paused; stopping"; return 1; }
  has_work || { echo "unit queue and upstream candidate list are empty; stopping"; return 1; }
  echo "== $(date) next run follows"
  return 0
} >> "$LOG" 2>&1
}

while one_run; do
  if ! weekly_gate; then
    echo "quota gate: $(cat "$REASON"); next run after $(date -d "@$(cat "$UNTIL")")" >> "$LOG"
    break
  fi
  sleep 60   # log files are named by the minute
done
