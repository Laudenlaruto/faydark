# libio of GCC 2.95.3 (vendored)

The C++ runtime's stream library (`_IO_*`), from the libstdc++-v2 of the game's toolchain. These
are libio files of GCC 2.95.3, unchanged, compiled the way the game's copy was; they are
not decompiled code. 234 functions match (`config/decompiled.txt`). C++ (143): streambuf.cc,
iostream.cc, filebuf.cc, stdiostream.cc, isgetline.cc, isscan.cc, sbscan.cc, ioassign.cc,
stdstreams.cc and the static initialisers of stdstrbufs.cc and streambuf.cc. C (91): all of genops.c (43),
fileops.c (17) and floatconv.c but one (21), `_IO_vfscanf` and its `__sccl`, and
filedoalloc.c, iopadn.c, iogetline.c, ioseekoff.c, ioseekpos.c, outfloat.c, ioungetc.c,
iogetc.c, ioputc.c.

- **Source:** `gcc-g++-2.95.3.tar.gz` from https://ftp.gnu.org/gnu/gcc/gcc-2.95.3/ (1,627,575
  bytes, sha256 `f82baf09502b0e908851bb983847c4431c8029493038e4b375c8a98f0ec7e73f`): its
  `libio/` directory, the files above and all the headers. Licence: GPL with the libio
  exception stated at the top of each file (`COPYING`).
- **`gen/_G_config.h`:** a stand-in for the header libio's `gen-params` script generates at
  build time for the target (newlib on the EE). What retail code shows: `_G_ssize_t` is `long`
  (64 bits: `_IO_least_marker` sign-extends its result, `_IO_file_read` truncates its count),
  and `_G_NEED_STDARG_H` (`_IO_va_list` is GCC's own).
- **Flags** (`config/cflags.txt`): `-mcheck-zero-division -G0 -g -fno-fast-math` (`_IO_dtoa`
  adds its three terms in source order), newlib's headers and `gccinc`,
  `-include .../wrap/malloc.h` (the game links with `--wrap=malloc,free...`),
  `--source-path=../../../../src/libio/` and `--assembler=ee-gcc2.9-991111`.

- The C++ files also get `-fexceptions` (retail's constructors have the cleanup code that
  calls `__rethrow`), unlike the game's own code.
- `gccinc/stddef.h` (newlib's stand-in) has GCC's C++ branches for these files: `NULL` is
  `__null`, no `wchar_t` typedef.

Not matching:
- `_IO_strtod` (317/978 instructions, the same kind of difference as newlib's `_strtod_r`);
- `endl` and `ends` (iostream.cc): retail's text differs (it tests `opfx()` inline), as a
  2.96 snapshot's would;
- the constructors `filebuf::filebuf()`, `(int)`, `(int, char *, int)` and
  `stdiobuf::stdiobuf(FILE *)`: identical but for the address of their entry in the file's
  exception table, which the per-function build (tools/eecc.py) does not link;
- `istream::gets` matches (tools/match.py) but is not listed: the exception-frame data
  (`__FRAME_BEGIN__`) starts right after it at an address that is not 8-aligned, and the
  function's object is padded over its first word.

The other C++ files (fstream, strstream, iomanip, ioextend...) have no function in the game.

Do not edit these files to change the code they compile to.
