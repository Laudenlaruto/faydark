# newlib 1.9.0 (vendored)

The game's C library is newlib built in Sony's EE toolchain tree (the binary keeps paths
such as `../../../../../../src/newlib/libc/machine/r5900/strncpy.S`). These are the
original newlib sources compiled the way that build compiled them; they are not
decompiled code. 189 functions match (`config/decompiled.txt`), and 2 more from the 1.8.2
text (`../newlib-1.8.2`): 139 of libc (stdio, stdlib (mprec, qsort, getenv, atoi, strtol...),
string, signal, ctype, locale, errno and the `reent` system-call shims) and 34 of libm (`libm/math` and
`libm/common`: fdlibm's double-precision functions and the wrappers).

- **Source:** `newlib-1.9.0.tar.gz` from https://sourceware.org/pub/newlib/ (3,366,421
  bytes, sha256 `8f7b9407b13b424876b3ecdc31acf593068b48332297a40ae9665d8cfc4ac4e7`).
  Only the C files with matched functions, the headers of their directories and
  `libc/include` are copied, unchanged. Licence: `COPYING.NEWLIB` (newlib's own collection
  of permissive licences).
- **`gccinc/`:** stand-ins for GCC 2.96's own `stddef.h`, `stdarg.h`, `float.h` and `limits.h`, which
  the toolchain does not ship (newlib's headers include them with the `__need_*`
  protocol).
- **`wrap/malloc.h`:** the game links with `--wrap=malloc,...`; given with `-include` to
  the files that call `malloc` (atexit.c), it makes the call go to `__wrap_malloc` as in retail.
- **Flags** (`config/cflags.txt`): the retail ones plus `-mcheck-zero-division -G0 -g`,
  `-fno-fast-math` (`_dtoa_r` adds its terms in source order; nothing else in libc changes),
  `-DMISSING_SYSCALL_NAMES` (newlib's configure sets it for targets whose system calls have no
  underscore: `_fdopen_r` calls `fcntl`, not `_fcntl`, and the `reent/*r.c` shims call `read`,
  `write`...),
  `--source-path=../../../../../../src/newlib/libc/<dir>/` (the original build's path,
  six levels up) and `--assembler=ee-gcc2.9-991111` (binutils 2.9-ee, as libxml2).

The version: 1.9.0 (December 2000) is the closest release. Its `vfprintf` has the
`CHECK_INIT`/`fp->_data` code retail has (1.8.2 does not), but two functions only match the
1.8.2 text (`exponent` of vfprintf.c, with its `char expbuf[MAXEXP]`, and `strerror`): the
game's copy is a development snapshot between the two releases (Sony's toolchain is dated
2000-10-03; 1.9.0 is from December 2000). Still different from both releases: `_vfprintf_r`,
`_strtod_r`, `__svfscanf` and `__sccl`.
**malloc** is `libc/stdlib/mallocr.c`, one object per function as the makefile builds it
(`mallocr_o.c`, `freer.c`, `reallocr.c`... define `INTERNAL_NEWLIB` and `DEFINE_MALLOC`,
`DEFINE_FREE`... and include it), with two R5900 settings that Sony's `sys/config.h` had and
retail shows: `-DMALLOC_ALIGNMENT=16` and `-DSIZE_T_SMALLER_THAN_LONG` (`_malloc_r` computes
`long_sub_size_t` both ways). `vfiprintf.c` is `-DINTEGER_ONLY vfprintf.c` the same way.
The entry points (`malloc`, `free`, `calloc`, `realloc`, `memalign`) and the lock
(`__malloc_lock`, `__malloc_unlock`) are Sony's, decompiled in `src/lib/newlib/malloc.c` and
`mlock.c`.

**libm** is `libm/math` (fdlibm), not `libm/mathfp`. Its flags differ from libc's in three ways,
each visible in retail code:
- `-D_IEEE_LIBM`: the wrappers (`w_*.c`, `wf_*.c`) only call the `__ieee754_*` function (no
  `matherr`/`errno` handling);
- `-fno-fast-math`: `__ieee754_log` keeps `(x-x)/zero`, which `-ffast-math` folds away;
- `-fno-builtin` (newlib's own configure sets it for every target): `atan` and
  `__ieee754_atan2` call `fabs` instead of inlining it.

The single-precision functions with real code are not in 1.9.0's text (retail has the
`FLT_UWORD_*` code): 16 of them match from 1.10.0, see `../newlib-1.10.0/README.md`.

Not from newlib: the R5900 string functions (assembly, Cygnus's port) and the system-call
layer (Sony's).

Do not edit these files to change the code they compile to.
