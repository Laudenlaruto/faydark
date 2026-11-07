# zlib 1.1.4 (vendored)

The game links zlib 1.1.4 ("deflate 1.1.4 Copyright 1995-2002 Jean-loup Gailly" in the
binary), all 86 functions, in the `.srs` code region. These are the original sources,
compiled the way the game's developers built them; they are not decompiled code. All 86
functions match (`config/decompiled.txt`).

- **Source:** `zlib-1.1.4.tar.gz` from https://zlib.net/fossils/ (181,144 bytes,
  sha256 `9e3e973174f9910fd51539ef9ce94c86a3943d4f897fab8e9adf4b19e6a8291e`). The 14
  library `.c` files and their headers are copied unchanged, except two lines marked
  "Faydark", where the game's copy evidently differed:
  - `zconf.h`: `uLong` is `unsigned int`. The game's zlib has a 32-bit `uLong` (crc32,
    compress, uncompress) while plain `unsigned long` stays 64-bit (adler32's sums are `daddu`).
  - `trees.c`: `MAX` compares with `>` instead of `>=` (build_tree; same value either way).
- **`sys/`:** stand-ins for the C library headers, which the toolchain does not ship. They
  follow newlib where its definitions turn into code: `errno` is `(*__errno())` and
  `ESPIPE` is 29 (destroy), `ferror`/`feof` read `FILE`'s `_flags` at 0x0C. The game links
  with `--wrap=malloc,calloc,free`: the declarations keep the C names and give them the
  `__wrap_` symbols (`__asm__`), because GCC 2.96 treats a function named `malloc` as
  returning fresh memory (gz_open's code depends on it).
- **Flags** (`config/cflags.txt`): the retail ones plus `-mcheck-zero-division` (deflate
  and inflate keep the divide checks), `-finline-functions` (compress inlines compress2;
  deflate's and trees' static helpers are inlined), `-G0` (globals by full address) and
  `-g`: built with debug info, which changes register allocation and scheduling in
  huft_build and gzread. The debug info itself is not linked (tools/eecc.py drops it).

Do not edit these files to change the code they compile to.

zlib is (C) 1995-2002 Jean-loup Gailly and Mark Adler; see the notice in `zlib.h`.
