#!/bin/sh
# Refresh the public upstream reference and rebuild the agent's candidate queue.
set -eu

ROOT=$(cd "$(dirname "$0")/../.." && pwd)
UPSTREAM="$ROOT/build/upstream"
URL=https://github.com/ensapra/champions-of-norrath.git

if [ ! -d "$UPSTREAM/.git" ]; then
  if [ -e "$UPSTREAM" ]; then
    echo "$UPSTREAM exists but is not an upstream git checkout" >&2
    exit 1
  fi
  git clone --depth 1 "$URL" "$UPSTREAM"
else
  git -C "$UPSTREAM" pull --ff-only --quiet
fi

python3 "$ROOT/tools/upstream_candidates.py" "$UPSTREAM"
