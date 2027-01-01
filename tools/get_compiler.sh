#!/bin/sh
# Download a compiler of the PS2 from decomp.me's compiler archive into tools/compilers/: tools/get_compiler.sh [name]
# Without a name the one that matches the retail build (Sony ee-gcc 2.96, "2.96-ee-001003-1"). They are 32-bit Linux binaries; tools/ee-cc
# runs them, where necessary in a linux/386 container. Each has to have the fingerprint of the file that this project was built with.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
NAME=${1:-ee-gcc2.96}
case $NAME in
  ee-gcc2.96) SHA256=0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a;;
  ee-gcc2.9-991111) SHA256=99cb5db603cd985b50fc6851157020ad69489f2227309ccf825bd43ac7bc19dd;;
  ee-gcc2.9-991111a) SHA256=f07d1f38afa847197fb816237dbce64e79b2d37b738cb93fa4df3ac7aa1d16f3;;
  ee-gcc2.9-991111-01) SHA256=ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8;;
  ee-gcc2.9-990721) SHA256=ad2ea68afff2be25d21a1d51a75e8a0eea8f259018e6580622355cd01b95676b;;
  *) echo "no fingerprint is known for $NAME: look at the file and add it here" >&2; exit 1;;
esac
FILE="$HERE/compilers/dl/$NAME.tar.xz"
mkdir -p "$HERE/compilers/dl" "$HERE/compilers/$NAME"
[ -f "$FILE" ] || curl -fsSL -o "$FILE" "https://github.com/decompme/compilers/releases/download/compilers/$NAME.tar.xz"
if command -v sha256sum > /dev/null; then IS=$(sha256sum < "$FILE"); else IS=$(shasum -a 256 < "$FILE"); fi
[ "${IS%% *}" = "$SHA256" ] || { echo "$FILE is not the file that it should be; nothing was unpacked" >&2; exit 1; }
tar xf "$FILE" -C "$HERE/compilers/$NAME"
# a machine that cannot run them by itself needs the container's image
[ -e /lib/ld-linux.so.2 ] || docker pull --platform linux/386 i386/debian:bookworm-slim > /dev/null
"$HERE/ee-cc" -V "$NAME" --version
