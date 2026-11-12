# libio of GCC 2.95.3 (vendored: the C files)

The C++ runtime's stream library (`_IO_*`), from the libstdc++-v2 of the game's toolchain. These
are the libio C files of GCC 2.95.3, unchanged, compiled the way the game's copy was; they are
not decompiled code. 91 functions match (`config/decompiled.txt`): all of genops.c (43),
fileops.c (17) and floatconv.c but one (21), `_IO_vfscanf` and its `__sccl`, and
filedoalloc.c, iopadn.c, iogetline.c, ioseekoff.c, ioseekpos.c, outfloat.c, ioungetc.c,
iogetc.c, ioputc.c.

- **Source:** `gcc-g++-2.95.3.tar.gz` from https://ftp.gnu.org/gnu/gcc/gcc-2.95.3/ (1,627,575
  bytes, sha256 `f82baf09502b0e908851bb983847c4431c8029493038e4b375c8a98f0ec7e73f`): its
  `libio/` directory, the 13 C files above and all the headers. Licence: GPL with the libio
  exception stated at the top of each file (`COPYING`).
- **`gen/_G_config.h`:** a stand-in for the header libio's `gen-params` script generates at
  build time for the target (newlib on the EE). What retail code shows: `_G_ssize_t` is `long`
  (64 bits: `_IO_least_marker` sign-extends its result, `_IO_file_read` truncates its count),
  and `_G_NEED_STDARG_H` (`_IO_va_list` is GCC's own).
- **Flags** (`config/cflags.txt`): `-mcheck-zero-division -G0 -g -fno-fast-math` (`_IO_dtoa`
  adds its three terms in source order), newlib's headers and `gccinc`,
  `-include .../wrap/malloc.h` (the game links with `--wrap=malloc,free...`),
  `--source-path=../../../../src/libio/` and `--assembler=ee-gcc2.9-991111`.

Not matching: `_IO_strtod` (317/978 instructions, the same kind of difference as newlib's
`_strtod_r`). Not tried yet: the C++ files (iostream.cc, streambuf.cc, filebuf.cc...).

Do not edit these files to change the code they compile to.
