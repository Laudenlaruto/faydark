# Build/compute worker for Faydark on an x86-64 Linux machine.
# The PS2 compiler (ee-gcc 2.96) is a 32-bit x86 Linux binary: libc6-i386 lets it
# run natively here, which makes compile-heavy jobs (decomp-permuter, batch
# matching) several times faster than through emulation on Apple Silicon.
# gdb drives the real compiler for tools/regalloc (register-allocation solving).
FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
      python3 python3-venv python3-pip git build-essential zlib1g-dev curl ca-certificates \
      xz-utils libc6-i386 libarchive-tools gdb \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work
