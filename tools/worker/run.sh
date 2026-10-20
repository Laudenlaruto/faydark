#!/bin/sh
# Run a command inside the faydark-worker container (repo mounted at the same path).
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
exec docker run --rm -i --cpus="${WORKER_CPUS:-16}" --memory="${WORKER_MEM:-6g}" \
  --user "$(id -u):$(id -g)" -e HOME="$ROOT/build/home" \
  -v "$ROOT:$ROOT" -w "$PWD" faydark-worker "$@"
