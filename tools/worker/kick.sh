#!/bin/sh
# From the Mac: update the worker's checkout and start a permuter batch in the
# background on it (no-op if one is already running).
#   tools/worker/kick.sh [minutes per function]
HOST=${WORKER_HOST:-nyx}
MIN=${1:-10}
ssh -o BatchMode=yes "$HOST" "cd ~/faydark && \
  if docker ps --no-trunc --format '{{.Command}}' | grep -q permute_all; then echo 'batch already running'; exit 0; fi; \
  git pull -q --ff-only && \
  nohup tools/worker/run.sh sh -c '.venv/bin/python configure.py --split > build/configure.log 2>&1; .venv/bin/python tools/permute_all.py --minutes $MIN -j 16' > build/permute_all.log 2>&1 < /dev/null & \
  echo 'batch started'"
