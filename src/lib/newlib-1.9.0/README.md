# newlib 1.9.0 (vendored)

The game's C library is newlib built in Sony's EE toolchain tree (the binary keeps paths
such as `../../../../../../src/newlib/libc/machine/r5900/strncpy.S`). These are the
original newlib sources compiled the way that build compiled them; they are not
decompiled code. 171 functions match (`config/decompiled.txt`), and 2 more from the 1.8.2
text (`../newlib-1.8.2`): 137 of libc (stdio, stdlib (mprec, qsort, getenv, atoi, strtol...),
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
`_strtod_r`, `_dtoa_r` (1145/1162 instructions), `__svfscanf` and `__sccl`.
**libm** is `libm/math` (fdlibm), not `libm/mathfp`. Its flags differ from libc's in three ways,
each visible in retail code:
- `-D_IEEE_LIBM`: the wrappers (`w_*.c`, `wf_*.c`) only call the `__ieee754_*` function (no
  `matherr`/`errno` handling);
- `-fno-fast-math`: `__ieee754_log` keeps `(x-x)/zero`, which `-ffast-math` folds away;
- `-fno-builtin` (newlib's own configure sets it for every target): `atan` and
  `__ieee754_atan2` call `fabs` instead of inlining it.

Not matching in libm: every single-precision function with real code (`__ieee754_sqrtf`,
`__ieee754_powf`, `__kernel_sinf`, `floorf`, `sinf`... 17 functions). Retail tests
`ix < 0x00800000` where 1.9.0 has the zero/subnormal/infinity code: these are the
`FLT_UWORD_IS_ZERO`/`FLT_UWORD_IS_FINITE` macros with `_FLT_NO_DENORMALS` and
`_FLT_LARGEST_EXPONENT_IS_NORMAL` (the R5900's FPU), which public newlib only got after
1.9.0. The next release, 1.10.0, is the one to try for them.

Not from newlib: the R5900 string functions (assembly, Cygnus's port), the system-call
layer (Sony's), and malloc's wrappers (`--wrap`).

Do not edit these files to change the code they compile to.
