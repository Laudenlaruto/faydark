#!/bin/sh
# Build GNU binutils for the PS2 Emotion Engine (R5900) into tools/binutils.
# Takes a few minutes. Needs a C compiler and make.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
VER=2.42
SHA256=f6e4d41fd5fc778b06b7891457b3620da5ecea1006c6a4a41ae998109f85a800
mkdir -p "$HERE/src" && cd "$HERE/src"
[ -f binutils-$VER.tar.xz ] || curl -fsSLO https://ftp.gnu.org/gnu/binutils/binutils-$VER.tar.xz
echo "$SHA256  binutils-$VER.tar.xz" | shasum -a 256 -c -
rm -rf binutils-$VER build && tar xf binutils-$VER.tar.xz && mkdir build && cd build
# --with-system-zlib: the bundled zlib does not compile against recent macOS SDKs.
../binutils-$VER/configure --target=mips64r5900el-ps2-elf --prefix="$HERE/binutils" \
  --disable-nls --disable-werror --disable-gdb --disable-gprofng --disable-sim \
  --disable-gold --with-system-zlib --without-zstd MAKEINFO=true
make -j"$(getconf _NPROCESSORS_ONLN)" MAKEINFO=true
make install MAKEINFO=true
echo "installed to $HERE/binutils/bin"
