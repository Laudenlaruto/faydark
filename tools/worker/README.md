# Server jobs

The jobs that need the PS2 compilers or run all day are on an x86-64 Linux server ("Nyx"), inside containers, without installing anything on the host.

| Job | Started by | What it does |
|---|---|---|
| [Dashboard](#dashboard) | `dashboard.sh` | two read-only pages on port 8765 |
| [Other models](#other-models) | `candidates.sh` | optional: let other AI models try functions |

The unattended agent and the permuter farm, which did much of the matching, were removed on 2026-12-31 when nothing was left for them; they are in the git
history (up to commit f24cf62e).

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

## Dashboard

`tools/worker/dashboard.sh` starts `faydark-dashboard` on port 8765 (`FAYDARK_DASH_PORT`); it restarts on its own. `/` shows the decompilation, `/port` the port to
the Mac (`pc/dashboard/`; its steps are in `status.json`). Run the script again after changing `dashboard.py`. What is being worked on comes from two small scripts on
the host, `tools/worker/interactive_status.py` and `pc/dashboard/port_status.py`.

## Other models

`tools/worker/candidates.sh` starts `faydark-candidates`, a small service on the Docker network `shared` (not published on the
host). It hands out functions with a ready prompt (`/tasks`), checks a model's C++ with the real compiler and matcher (`/try`,
answering with the differences for a retry) and keeps statistics (`/stats`, `build/candidates/results.jsonl`).

No model output is committed directly:

- exact matches go to `build/candidates/matched/`, to be reviewed (`tools/unit.py` lists them);
- after the last retry, the best version that compiles goes to `build/candidates/permuter-queue/`.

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
