#!/bin/sh
# (Re)start the read-only progress dashboard on the worker host:
#   tools/worker/dashboard.sh            -> http://<host>:8765/
# Runs in the faydark-worker image, restarts with Docker (also after a reboot).
# The repo is mounted read-only; --pid=host lets it check the agent's lock pid.
# Rerun after pulling changes to dashboard.py / dashboard.html.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
PORT=${FAYDARK_DASH_PORT:-8765}
docker rm -f faydark-dashboard > /dev/null 2>&1
exec docker run -d --name faydark-dashboard --restart unless-stopped --pid=host \
  --cpus=1 --memory=512m --user "$(id -u):$(id -g)" -e HOME=/tmp \
  -p "$PORT:$PORT" -v "$ROOT:$ROOT:ro" -w "$ROOT" faydark-worker \
  .venv/bin/python tools/worker/dashboard.py --port "$PORT"
