# newlib 1.8.2 (vendored, two files)

The game's C library is a newlib snapshot between 1.8.2 and 1.9.0 (see
`../newlib-1.9.0/README.md`, which has everything else). Two functions have the 1.8.2 text:

- `libc/stdio/vfprintf.c`: only `exponent` is listed (`char expbuf[MAXEXP]`: a 320-byte frame in
  retail; 1.9.0 has `expbuf[40]`). The file's other functions match from the 1.9.0 copy or not at all.
- `libc/string/strerror.c`: `strerror`.

- **Source:** `newlib-1.8.2.tar.gz` from https://sourceware.org/pub/newlib/, unchanged
  (the headers next to vfprintf.c are those of its directory). Licence: `COPYING.NEWLIB`.
- **Flags** (`config/cflags.txt`): as newlib-1.9.0's libc, with the 1.9.0 `libc/include` and
  `gccinc`.

Do not edit these files to change the code they compile to.
