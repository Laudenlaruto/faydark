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
