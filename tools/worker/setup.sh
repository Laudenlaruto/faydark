#!/bin/sh
# One-time setup inside the worker container.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build/home
[ -x .venv/bin/python ] || python3 -m venv .venv
.venv/bin/pip install -q -r requirements.txt toml Levenshtein
[ -x tools/binutils/bin/mips64r5900el-ps2-elf-as ] || tools/build_binutils.sh > build/binutils.log 2>&1
if [ ! -x tools/compilers/ee-gcc2.96/bin/ee-gcc ]; then
  mkdir -p tools/compilers/dl tools/compilers/ee-gcc2.96
  curl -fsSL -o tools/compilers/dl/ee-gcc2.96.tar.xz https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz
  tar xf tools/compilers/dl/ee-gcc2.96.tar.xz -C tools/compilers/ee-gcc2.96
fi
tools/compilers/ee-gcc2.96/bin/ee-gcc --version
# libxml2 is assembled with this package's binutils 2.9-ee (config/cflags.txt --assembler=)
if [ ! -x tools/compilers/ee-gcc2.9-991111/ee/bin/as ]; then
  mkdir -p tools/compilers/dl tools/compilers/ee-gcc2.9-991111
  curl -fsSL -o tools/compilers/dl/ee-gcc2.9-991111.tar.xz https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.xz
  tar xf tools/compilers/dl/ee-gcc2.9-991111.tar.xz -C tools/compilers/ee-gcc2.9-991111
fi
tools/get_ext_tools.sh
.venv/bin/python configure.py --split > build/configure.log 2>&1
echo "setup done"
