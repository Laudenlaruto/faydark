#!/bin/sh
# Third-party decomp helpers (not committed): m2c (asm -> draft C) and decomp-permuter.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$HERE/ext"
[ -d "$HERE/ext/m2c" ] || git clone -q --depth 1 https://github.com/matt-kempster/m2c.git "$HERE/ext/m2c"
[ -d "$HERE/ext/decomp-permuter" ] || git clone -q --depth 1 https://github.com/simonlindholm/decomp-permuter.git "$HERE/ext/decomp-permuter"
"$HERE/../.venv/bin/pip" install -q pycparser
echo "ok"
