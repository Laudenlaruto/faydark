#!/bin/sh
# Download the compiler that matches the retail build (Sony ee-gcc 2.96,
# "2.96-ee-001003-1") from decomp.me's compiler archive into tools/compilers/.
# It is a 32-bit Linux binary; tools/ee-cc runs it in a linux/386 container.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
NAME=${1:-ee-gcc2.96}
mkdir -p "$HERE/compilers/dl" "$HERE/compilers/$NAME"
cd "$HERE/compilers/dl"
[ -f "$NAME.tar.xz" ] || curl -fsSLO "https://github.com/decompme/compilers/releases/download/compilers/$NAME.tar.xz"
tar xf "$NAME.tar.xz" -C "$HERE/compilers/$NAME"
docker pull --platform linux/386 i386/debian:bookworm-slim >/dev/null
"$HERE/ee-cc" -V "$NAME" --version
