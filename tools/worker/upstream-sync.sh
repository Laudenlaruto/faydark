#!/bin/sh
# Check out the reviewed upstream reference revision and rebuild the agent's candidate queue.
# The revision is pinned in config/upstream-rev.txt: the agent reads these files, so a new
# upstream revision is looked at first (`git -C build/upstream log -p <old>..origin/main`)
# and then pinned by hand.
set -eu

ROOT=$(cd "$(dirname "$0")/../.." && pwd)
UPSTREAM="$ROOT/build/upstream"
URL=https://github.com/ensapra/champions-of-norrath.git
REV=$(cat "$ROOT/config/upstream-rev.txt")

if [ ! -d "$UPSTREAM/.git" ]; then
  if [ -e "$UPSTREAM" ]; then
    echo "$UPSTREAM exists but is not an upstream git checkout" >&2
    exit 1
  fi
  git clone --quiet "$URL" "$UPSTREAM"
fi
if [ "$(git -C "$UPSTREAM" rev-parse HEAD)" != "$REV" ]; then
  git -C "$UPSTREAM" cat-file -e "$REV^{commit}" 2>/dev/null || git -C "$UPSTREAM" fetch --quiet origin
  git -C "$UPSTREAM" checkout --quiet --detach "$REV"
fi

python3 "$ROOT/tools/upstream_candidates.py" "$UPSTREAM"
