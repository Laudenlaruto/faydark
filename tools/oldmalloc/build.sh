#!/bin/sh
# tools/oldmalloc/build.sh <mallocr.c> <out.so> (tools/eecc.py runs it): needs only a gcc that knows -m32 (no 32-bit headers or libraries)
D=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d)
echo 'typedef void FILE; extern FILE *stderr; int fprintf(FILE *, const char *, ...);' > "$T/stdio.h"
echo 'void *memcpy(void *, const void *, unsigned); void *memset(void *, int, unsigned);' > "$T/string.h"
cp "$1" "$T/mallocr.c"
gcc -m32 -shared -nostdlib -fPIC -O1 -std=gnu89 -w -fno-builtin -fno-strict-aliasing -fwrapv -fno-stack-protector \
  -fno-tree-loop-distribute-patterns -nostdinc -I"$T" -I"$(gcc -print-file-name=include)" "$D/oldmalloc.c" -o "$2"
rc=$?; rm -r "$T"; exit $rc
