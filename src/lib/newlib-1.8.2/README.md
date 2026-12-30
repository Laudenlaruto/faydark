# newlib 1.8.2 (vendored)

The game's C library is a newlib snapshot between 1.8.2 and 1.9.0 (see
`../newlib-1.9.0/README.md`, which has everything else). One function is built from the 1.8.2 text:
`strerror` (`libc/string/strerror.c`).

`libc/stdio/vfprintf.c` is here for comparison only: no function is taken from it any more, see
`../newlib-2000-10/README.md`.

- **Source:** `newlib-1.8.2.tar.gz` from https://sourceware.org/pub/newlib/, unchanged
  (the headers next to vfprintf.c are those of its directory). Licence: `COPYING.NEWLIB`.
- **Flags** (`config/cflags.txt`): as newlib-1.9.0's libc, with the 1.9.0 `libc/include` and
  `gccinc`.

Do not edit these files to change the code they compile to.
