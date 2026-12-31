# Server jobs

The jobs that need the PS2 compilers or run all day are on an x86-64 Linux server ("Nyx"), inside containers, without installing anything on the host.

What runs all the time is the [dashboard](#dashboard). The unattended agent, the permuter farm and the service for other AI models, which did much of the matching,
were removed on 2026-12-31 when nothing was left for them; they are in the git history (up to commit f24cf62e).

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
