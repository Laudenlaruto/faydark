#!/bin/sh
# (Re)start the candidate service for the n8n model-testing workflow:
#   tools/worker/candidates.sh
# It joins n8n's Docker network ($N8N_NETWORK, default "shared") as
# http://faydark-candidates:8770 and is not published on the host: it compiles
# whatever code it is sent (never runs it), so only n8n should reach it.
# Rerun after pulling changes to tools/worker/candidates.py.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
docker rm -f faydark-candidates > /dev/null 2>&1
exec docker run -d --name faydark-candidates --restart unless-stopped \
  --network "${N8N_NETWORK:-shared}" --cpus=4 --memory=2g \
  --user "$(id -u):$(id -g)" -e HOME="$ROOT/build/home" \
  -v "$ROOT:$ROOT" -w "$ROOT" faydark-worker \
  .venv/bin/python tools/worker/candidates.py --port 8770
