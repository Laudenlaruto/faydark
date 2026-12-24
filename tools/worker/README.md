# Compute worker

Runs the CPU-heavy jobs (decomp-permuter, batch compile/match) on a faster x86-64
Linux box, inside one container, without installing anything on the host.

[Workflow diagram](../../docs/decompilation-workflow.png) (editable Graphviz
source: [decompilation-workflow.dot](../../docs/decompilation-workflow.dot)).

## Workflow recap

The workflow has three ways to make progress, all using the retail game as the
ground truth:

1. **Claude on Nyx** runs from cron every 10 minutes when its lock and quota
   gates allow. It refreshes upstream references, works through candidates and
   the current unit queue, and commits verified source changes.
2. **The permuter farm on Nyx** uses idle time to search NONMATCHING drafts for
   exact or improved matches. It pauses when Claude can run; clean exact matches
   are minimized, checked against the full retail build, and committed.
3. **Optional model workers** (the local Mac Ollama runner or n8n providers)
   request functions from Nyx's candidate service. Nyx compiles and checks every
   reply; exact todo matches are staged for Claude to review and integrate.
   After retries are exhausted, the best compiling mismatch can also feed the
   permuter farm.

Every proposed function must pass the real EE-GCC matcher. Integrated changes
must also pass the full retail-image build before they are accepted. Mismatches
remain drafts with feedback for a later retry; model output is never committed
directly. The dashboard provides a read-only view of queues, runs, quota, farm
results and candidate statistics.

```bash
# on the worker host, once
git clone git@github.com:Laudenlaruto/faydark.git ~/faydark && cd ~/faydark
docker build -t faydark-worker tools/worker
mkdir -p iso && scp <mac>:path/to/iso/SLUS_205.65 iso/      # your own copy of the game
tools/worker/run.sh tools/worker/setup.sh                  # venv, binutils, compiler, split
tools/worker/run.sh .venv/bin/ninja                        # must print OK
```

`tools/worker/run.sh <cmd>` runs a command in the container with the repo
mounted at the same path, capped at 16 CPUs / 6 GB so the host's other
services keep running.

## Unattended Claude Code agent

`docker build -t faydark-agent -f tools/worker/Dockerfile.agent tools/worker`, log in
once (`claude auth login` inside the image, with `$HOME` = `~/faydark-agent`), then:

```
*/10 * * * * /home/lauden/faydark/tools/worker/agent-run.sh
```

The agent runs `--model sonnet`, the current Sonnet for the Claude Code in the image (2026-12-22: Claude Code 2.1.356,
Claude Sonnet 5.6; the image with Claude Code 2.1.310 and Sonnet 5.5 is kept as `faydark-agent:claude-2.1.310`). Rebuild
the image with `--no-cache` to update Claude Code. Its permissions (tools/worker/agent-settings.json) allow any command and
file edit except a deny list (pushing and history rewriting, the network, `rm -r`, `docker`, `tools/`, `.claude/`, `.git/`,
`iso/`); the host undoes changes outside the agent's paths and pushes nothing that touches tools/ or adds fake matches.

Runs follow each other while the plan's quota allows. Each run works up to ~80
minutes on `tools/worker/agent-prompt.md`, commits after every matched function,
and pushes. Before each run the host checks out the upstream revision pinned in
`config/upstream-rev.txt` (review a newer one, then pin it by hand: the agent reads
these files) into the ignored `build/upstream/` directory, writes
`build/upstream-candidates.md` (unit by unit in queue order, compiler-generated
functions left out), and tries to promote any existing upstream-
confirmed draft that matches locally. The agent then uses the upstream C as a
reference to adapt new functions into Faydark's C++ source; every function still
needs the local matcher and full retail-image check. The manifest is regenerated
after each run, so imported functions drop out and the next candidates appear.
This uses the existing 10-minute cron and quota gate; it stops when both queues
are empty or the quota pauses it. `touch build/.agent.pause` still stops runs.

The plan's quota is shared with interactive use, so:
- a run is stopped when the 5-hour window reaches 80% (`SESSION_CAP`), and the
  next one waits for that window's reset;
- no run starts while the 7-day window is used faster than an even pace + 25%,
  or above 90% (`WEEKLY_CAP`, `WEEKLY_MARGIN`).
Set these on the crontab line to tune them. `build/.agent.limited-until` and
`.agent.limited-reason` say when and why the runner waits. Unverified work of an
interrupted run is saved in `build/agent-leftovers/` and the next run is told
to look at it. `touch build/.agent.pause` stops new runs; `rm` it to resume. To pause for a
while only, write the end into it: `date -d '+30 min' +%s > build/.agent.pause`. Logs:
`build/agent-logs/`.

## Progress dashboard

`tools/worker/dashboard.sh` starts a read-only web page on port 8765 (Docker
container `faydark-dashboard`, restarts on its own). It shows agent state, Claude
quota, progress over time, the queue, runs with their reports, the live log,
NONMATCHING drafts, permuter results and recent commits. Rerun the script after
pulling changes to `dashboard.py` / `dashboard.html`.

## Testing other AI models (n8n)

`tools/worker/candidates.sh` starts **faydark-candidates**, a small service on the
Docker network of n8n (`shared`, not published on the host). It hands out
functions with a ready prompt (`/tasks`), checks a model's C++ with the real
compiler and matcher (`/try`, answering with the diff for a retry) and keeps
per-model statistics (`/stats`, `build/candidates/results.jsonl`). Matched
not-yet-decompiled functions land in `build/candidates/matched/`; the Claude agent
integrates them at the start of its runs (`tools/unit.py` lists them as `candidate`).

`tools/worker/n8n-candidates.json` is the n8n workflow that drives it (import it
in n8n). Swap its chat-model node for any provider, set `model_label`, run;
`benchmark` mode compares models on already-matched functions, `todo` mode
works on real unsolved ones.

For an Ollama model running on your Mac, `python3
tools/worker/local_ollama_candidates.py --tasks 1 --max-attempts 2` uses an SSH
tunnel to Nyx's candidate service, so the model stays local while Nyx compiles
and checks its draft. When available, the task includes the upstream-matched C
as reference-only context. Exact matches are saved in Nyx's
`build/candidates/matched/` for the unattended agent to review; no tracked
source is edited or committed. Todo mode defaults to small (at most 128-byte),
upstream-backed tasks with local declarations available; it ranks these by
upstream source complexity and skips constructors, destructors and operators.
It also skips GCC template instantiations and methods unless the owning class
and method declaration are present in the local compile scope, and skips GCC
RTTI `type_info` helper functions. This generated-code filter also applies to
benchmark samples. Prompts now require only the requested function definition,
not surrounding class declarations or prototypes. Compiler retries receive the
first actionable diagnostics and are told not to invent external symbols or
duplicate class definitions. Use `--all-candidates` to disable the easy-task
filter (generated RTTI helpers remain excluded). If two consecutive attempts
reproduce the same compiler failure or unchanged mismatch, the service ends the
series early and sends its best compiling mismatch to the farm rather than
spending the remaining attempts on the same result.
After retries are exhausted, the service queues the best compiling mismatch in
`build/candidates/permuter-queue/`; compile failures and incomplete replies are
not queued. The farm gives it the original unit's header and declaration scope.
A clean exact result is staged for Claude to integrate, and an improved clean
result is returned to the queue for a later farm round. No tracked source is
edited and model output is not committed directly.

To focus the local model on importing upstream-confirmed functions, run
`python3 tools/worker/local_ollama_candidates.py --mode upstream --continuous
--tasks 1 --max-attempts 10`. This mode selects only unmatched Faydark functions
whose retail addresses have matched upstream source and whose local compile
scope is available. Before requesting model output, the candidate service
extracts that upstream function, renames it to Faydark's function name, and
adds only referenced shared typedefs/macros missing from Faydark's scope, then
compiles and checks it in that local scope. An exact local match is staged
immediately without a model rewrite. Otherwise the compiler/matcher result is
included in the model prompt, so the model can focus on the concrete adaptation
needed. Direct-check results are cached against the upstream source, shared
declarations, and local compile scope; a change triggers a fresh check. The prompt allows
the model to include minimal missing
struct/class layouts, globals, or prototypes needed to translate the upstream
function; ordinary todo mode continues to forbid new class/struct definitions.
Every model result still must compile and match locally before it is staged for
the normal integration flow. Unlike `--all-candidates`, this mode does not spend
requests on functions without an upstream match.

Use `--mode benchmark --tasks 10 --max-attempts 1 --seed 1` to measure the
model on already-matched functions without creating candidates for integration.
The runner persists the first selected set of mangled IDs in
`build/candidates/benchmark-sample.json` and reuses it on later runs, even if
the eligible-function pool changes. Each model's completed functions are
skipped, so use a distinct `--model-label` for each model or prompt version
being compared against that sample. Change the model or prompt between runs;
the label keeps each run's server-side history separate. Per-run attempts and results are saved to
`build/candidates/benchmarks/`; use `--benchmark-sample PATH` to keep separate
samples or start a fresh sample. For example, run each model with the same
sample path and a unique label:

```bash
python3 tools/worker/local_ollama_candidates.py --mode benchmark --tasks 10 \
  --max-attempts 1 --model MODEL_A --model-label comparison-a
python3 tools/worker/local_ollama_candidates.py --mode benchmark --tasks 10 \
  --max-attempts 1 --model MODEL_B --model-label comparison-b
```

The benchmark does not include upstream C in its prompt. The dashboard's
"Model → permuter candidates" panel shows queued, processing, improved, staged,
integrated, and rejected outcomes with recent status history.

Add `--continuous` to keep requesting batches. The runner waits and polls again
when no eligible functions are available; press Ctrl-C to stop. The Mac must
stay awake with Ollama running, and Nyx's candidate service must remain
available. For example:

```bash
python3 tools/worker/local_ollama_candidates.py --continuous --tasks 1 --max-attempts 10
```

## Permuter farm

`tools/worker/permute-farm.sh` (cron, every 10 minutes) runs a round of
`tools/worker/permute_farm.py` whenever the agent is idle, i.e. waiting for its
quota: it ranks the NONMATCHING drafts by aligned score (same size first), runs
decomp-permuter on the near misses (10 minutes each, 50 per round) and reduces
every exact match with `tools/minimize_perm.py` to its minimal change, labelled
`clean` (apply it) or `fake`/`permissive` (only a trick matches). Results:
`build/permute-farm/results.json`, clean bodies in `build/permute-farm/clean/`;
the agent applies them at the start of its runs. The farm also processes
compiling mismatches from the optional model workers' candidate queue.
`touch build/.farm.pause` stops it.

The agent can steer the farm with `PERM_` hints: `src/perm/<mangled>.cpp` holds
the draft with decomp-permuter macros around the spots to search
([src/perm/README.md](../../src/perm/README.md)); the farm takes hinted drafts
first, and an edited hint makes the draft due again.

The farm applies `clean` exact matches itself (minimal change, tidied, verified with
the full build, committed and pushed as "Decompile X (permuter farm)"); the agent
tidies names afterwards. Once every near miss was tried in the last week, rounds
take the second tier (drafts >= 60% aligned, 20 minutes each). A round stops as soon
as the agent could start, and the agent skips a cron tick while a round is going.
