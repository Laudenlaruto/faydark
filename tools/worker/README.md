# Compute worker

Runs the CPU-heavy jobs (decomp-permuter, batch compile/match) on a faster x86-64
Linux box, inside one container, without installing anything on the host.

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
once (`claude login` inside the image, with `$HOME` = `~/faydark-agent`), then:

```
*/10 * * * * /home/lauden/faydark/tools/worker/agent-run.sh
```

Runs follow each other while the plan's quota lasts. Each run works ~80 minutes
on `tools/worker/agent-prompt.md` and pushes. When a run hits the usage limit,
the reset time goes into `build/.agent.limited-until` and nothing starts before
it. `touch build/.agent.pause` stops new runs; `rm` it to resume. Logs:
`build/agent-logs/`.

## Progress dashboard

`tools/worker/dashboard.sh` starts a read-only web page on port 8765 (Docker
container `faydark-dashboard`, restarts on its own). It shows agent state, Claude
quota, progress over time, the queue, runs with their reports, the live log,
NONMATCHING drafts, permuter results and recent commits. Rerun the script after
pulling changes to `dashboard.py` / `dashboard.html`.
