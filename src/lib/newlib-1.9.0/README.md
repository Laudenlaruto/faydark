# newlib 1.9.0 (vendored)

The game's C library is newlib built in Sony's EE toolchain tree (the binary keeps paths
such as `../../../../../../src/newlib/libc/machine/r5900/strncpy.S`). These are the
original newlib sources compiled the way that build compiled them; they are not
decompiled code. 107 functions match (`config/decompiled.txt`): stdio, stdlib (mprec,
qsort, getenv, atoi...), string, signal and ctype.

- **Source:** `newlib-1.9.0.tar.gz` from https://sourceware.org/pub/newlib/ (3,366,421
  bytes, sha256 `8f7b9407b13b424876b3ecdc31acf593068b48332297a40ae9665d8cfc4ac4e7`).
  Only the C files with matched functions, the headers of their directories and
  `libc/include` are copied, unchanged. Licence: `COPYING.NEWLIB` (newlib's own collection
  of permissive licences).
- **`gccinc/`:** stand-ins for GCC 2.96's own `stddef.h`, `stdarg.h` and `float.h`, which
  the toolchain does not ship (newlib's headers include them with the `__need_*`
  protocol).
- **Flags** (`config/cflags.txt`): the retail ones plus `-mcheck-zero-division -G0 -g`,
  `--source-path=../../../../../../src/newlib/libc/<dir>/` (the original build's path,
  six levels up) and `--assembler=ee-gcc2.9-991111` (binutils 2.9-ee, as libxml2).

The version: 1.9.0 (December 2000) is the closest release. Its `vfprintf` has the
`CHECK_INIT`/`fp->_data` code retail has (1.8.2 does not), but `_vfprintf_r`, `_strtod_r`
and `_fdopen_r` still differ: the game's copy is probably a development snapshot near it.
Not from newlib: the R5900 string functions (assembly, Cygnus's port), the system-call
layer (Sony's), and malloc's wrappers (`--wrap`).

Do not edit these files to change the code they compile to.
