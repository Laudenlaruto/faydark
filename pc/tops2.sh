#!/bin/sh
# For the work on 64 bits: sends the changed sources to the copy on the build server and checks there that every function still matches the PS2's.
#    pc/tops2.sh user@host copy [files...]        (without files: everything that changed since main, and what includes it)
H=$1; C=$2; shift 2
cd "$(dirname "$0")/.." || exit 1
(git diff --name-only origin/main -- src config; git ls-files -o --exclude-standard src) | sort -u > build/changed.txt
rsync -a --files-from=build/changed.txt . "$H:$C/" && ssh "$H" "cd $C && build/par.sh '.venv/bin/python build/chk2.py ${*:---all}' | cut -c1-300; python3 tools/fakematch.py | tail -1"
