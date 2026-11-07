# zlib 1.1.4 (vendored)

The game links zlib 1.1.4 ("deflate 1.1.4 Copyright 1995-2002 Jean-loup Gailly" in the
binary), all 86 functions, in the `.srs` code region. These are the original sources,
compiled with the original flags; they are not decompiled code.

- **Source:** `zlib-1.1.4.tar.gz` from https://zlib.net/fossils/ (181,144 bytes,
  sha256 `9e3e973174f9910fd51539ef9ce94c86a3943d4f897fab8e9adf4b19e6a8291e`). The 14
  library `.c` files and their headers are copied unchanged, except:
  - `zconf.h`: `uLong` is `unsigned int` (marked "Faydark" in the file). The game's zlib
    has a 32-bit `uLong` (crc32, compress, uncompress) while plain `unsigned long` stays
    64-bit (adler32's sums are `daddu`).
- **`sys/`:** stand-ins for the C library headers, which the toolchain does not ship. They
  follow newlib where its definitions turn into code: `errno` is `(*__errno())`, `ferror`
  and `feof` read `FILE`'s `_flags` at 0x0C, and `malloc`/`calloc`/`free` are the
  `__wrap_` versions (the game links with `--wrap`).
- **Flags** (`config/cflags.txt`): the retail ones plus `-mcheck-zero-division`
  (deflate and inflate keep the divide checks), `-finline-functions` (compress inlines
  compress2; deflate's and trees' static helpers are inlined) and `-G0` (globals by full
  address).

**Matched:** 79 of 86 functions (`config/decompiled.txt`). Not listed:

| Function | File | Why |
|---|---|---|
| `build_tree` | trees.c | 230/232: one compare written the other way round (`sltu`/`movz`) |
| `gz_open`, `destroy`, `gzread` | gzio.c | 163/194, 61/69, 163/171: the stdio calls differ |
| `gzdopen` | gzio.c | code matches; its string literal is emitted with `check_header`, which is not linked |
| `huft_build`, `inflate_trees_dynamic` | inftrees.c | 280/390, 116/126 |

Do not edit these files to make the rest match: a function that needs other code
belongs in a decompiled source file of its own, like the game code.

zlib is (C) 1995-2002 Jean-loup Gailly and Mark Adler; see the notice in `zlib.h`.
