# Server jobs

The CPU-heavy and unattended jobs run on an x86-64 Linux server ("Nyx"), inside containers, without installing anything on the
host. The retail game is the judge of all of them: a function must pass the matcher and the full build before it is accepted.

**The matching work is finished** (December 2026), so the agent and the farm are paused. The dashboard still runs.

| Job | Started by | What it does |
|---|---|---|
| [Unattended agent](#unattended-agent) | cron, `agent-run.sh` | Claude Code works through the queue and commits matches |
| [Permuter farm](#permuter-farm) | cron, `permute-farm.sh` | searches the drafts while the agent is idle |
| [Dashboard](#dashboard) | `dashboard.sh` | a read-only page on port 8765 |
| [Other models](#other-models) | `candidates.sh` | optional: lets other AI models try functions |

[Workflow diagram](../../docs/decompilation-workflow.png) (source: [decompilation-workflow.dot](../../docs/decompilation-workflow.dot)).

To stop them (from the repo root on the server):

| | |
|---|---|
| `touch build/.agent.pause` | no new agent runs; `rm` it to resume |
| `date -d '+30 min' +%s > build/.agent.pause` | the same, until then |
| `touch build/.farm.pause` | no new farm rounds |

## Setup

```bash
git clone git@github.com:Laudenlaruto/faydark.git ~/faydark && cd ~/faydark
docker build -t faydark-worker tools/worker
mkdir -p iso && scp <mac>:path/to/iso/SLUS_205.65 iso/      # your own copy of the game
tools/worker/run.sh tools/worker/setup.sh                  # venv, binutils, compiler, split
tools/worker/run.sh .venv/bin/ninja                        # must print OK
```

`tools/worker/run.sh <cmd>` runs a command in the container with the repo mounted at the same path. It is capped at 16 CPUs and
6 GB (`WORKER_CPUS`, `WORKER_MEM`) so that the host's other services keep running.

## Unattended agent

Build the image with `docker build -t faydark-agent -f tools/worker/Dockerfile.agent tools/worker` (`--no-cache` updates Claude
Code), log in once (`claude auth login` inside it, with `$HOME` = `~/faydark-agent`), then add to the crontab:

```
*/10 * * * * /home/lauden/faydark/tools/worker/agent-run.sh
```

**A run** works for up to ~80 minutes on [agent-prompt.md](agent-prompt.md) and commits after every matched function; the host
pushes. The model is the current Sonnet (`AGENT_MODEL` changes it). Before each run the host

- checks out the upstream revision pinned in `config/upstream-rev.txt` into `build/upstream/`. The agent reads these files, so
  review a newer revision before you pin it;
- writes `build/upstream-candidates.md`, the queue of functions that upstream has matched;
- promotes drafts that upstream confirms and that match here too.

**What it may do** is in [agent-settings.json](agent-settings.json): any command and file edit except a deny list (pushing and
rewriting history, the network, `rm -r`, `docker`, `tools/`, `.claude/`, `.git/`, `iso/`). The host undoes changes outside the
agent's paths and pushes nothing that touches `tools/` or adds fake matches.

**Quota.** The plan is shared with interactive use. Set these on the crontab line to change them:

| | Default | |
|---|---|---|
| `SESSION_CAP` | 80 % | a run stops when the 5-hour window reaches it; the next waits for the reset |
| `WEEKLY_CAP` | 90 % | no run starts above it |
| `WEEKLY_MARGIN` | 25 % | no run starts while the 7-day window is this far ahead of an even pace |

**When something looks stuck:** `build/.agent.limited-until` and `.agent.limited-reason` say when and why the runner waits, logs are
in `build/agent-logs/`, and unverified work of an interrupted run is in `build/agent-leftovers/` (the next run is told to look at it).

## Permuter farm

```
5-59/10 * * * * /home/lauden/faydark/tools/worker/permute-farm.sh
```

A round runs only while the agent is idle, and stops as soon as the agent could start. It

1. ranks the `NONMATCHING` drafts, those with hints first ([src/perm/README.md](../../src/perm/README.md)), then the closest;
2. runs decomp-permuter on them (10 minutes each, 50 minutes per round; drafts at least 60 % aligned get 20 minutes once every near miss
   was tried in the last week);
3. reduces an exact match to its smallest change (`tools/minimize_perm.py`) and labels it `clean`, or `fake`/`permissive` when only
   a trick matches;
4. applies `clean` ones itself, checks them with the full build, and commits and pushes them.

Results: `build/permute-farm/results.json`, clean bodies in `build/permute-farm/clean/`.

## Dashboard

`tools/worker/dashboard.sh` starts `faydark-dashboard` on port 8765 (`FAYDARK_DASH_PORT`); it restarts on its own. It shows progress,
the queue, runs and their reports, quota, drafts, permuter results and recent commits. Run the script again after changing
`dashboard.py` or `dashboard.html`. The port to the Mac has a page of its own at `/port` (`pc/dashboard/`; its steps are in `status.json`).

## Other models

`tools/worker/candidates.sh` starts `faydark-candidates`, a small service on the Docker network `shared` (not published on the
host). It hands out functions with a ready prompt (`/tasks`), checks a model's C++ with the real compiler and matcher (`/try`,
answering with the differences for a retry) and keeps statistics (`/stats`, `build/candidates/results.jsonl`).

No model output is committed directly:

- exact matches go to `build/candidates/matched/`, where the agent reviews and integrates them (`tools/unit.py` lists them);
- after the last retry, the best version that compiles goes to the farm (`build/candidates/permuter-queue/`).

**n8n:** import `n8n-candidates.json`, choose a chat model, set `model_label` and run.

**Ollama on your Mac:** `local_ollama_candidates.py` reaches the service through an SSH tunnel, so the model stays on the Mac and
the server compiles.

```bash
python3 tools/worker/local_ollama_candidates.py --tasks 1 --max-attempts 2                                  # small open functions
python3 tools/worker/local_ollama_candidates.py --mode upstream --continuous --tasks 1 --max-attempts 10    # adapt upstream's C
python3 tools/worker/local_ollama_candidates.py --mode benchmark --tasks 10 --max-attempts 1 --seed 1       # measure a model
```

| Mode | Functions | |
|---|---|---|
| `todo` (default) | easy open ones: at most 128 bytes (`--max-size`), matched by upstream | `--all-candidates` turns the easy filter off. Compiler-generated functions are always left out |
| `upstream` | open ones that upstream has matched | upstream's function is tried as it is first; a model is asked only if it does not match |
| `benchmark` | matched ones | creates no candidates and shows the model no upstream code |

- `--continuous` keeps going and waits when nothing is available; Ctrl-C stops it. The Mac must stay awake.
- Two attempts in a row with the same error or difference end the series early.
- To compare models, use the same sample (`build/candidates/benchmark-sample.json`, or `--benchmark-sample PATH`) and a different
  `--model-label` for each model or prompt version. Results are in `build/candidates/benchmarks/`.
