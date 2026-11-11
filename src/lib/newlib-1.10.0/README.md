# newlib 1.10.0 (vendored: the single-precision fdlibm)

The game's C library is a newlib snapshot from Sony's EE toolchain tree (see
`../newlib-1.9.0/README.md`, which has libc and the double-precision libm). Its float
functions have code that public newlib only got after 1.9.0: the `FLT_UWORD_*` macros of
`fdlibm.h`. These are the 1.10.0 files, unchanged; 16 functions match
(`config/decompiled.txt`): `__ieee754_{acosf,atan2f,expf,powf,sqrtf}`,
`__kernel_{cosf,sinf,tanf,rem_pio2f}`, `atanf`, `ceilf`, `cosf`, `floorf`, `sinf`, `tanf`,
`scalbnf`.

- **Source:** `newlib-1.10.0.tar.gz` from https://sourceware.org/pub/newlib/ (3,647,395
  bytes, sha256 `69b62ad4c746a9acaf4f898772549f6da49f228f83a95efce7e88ae1d88c5a84`).
  Licence: `COPYING.NEWLIB`.
- **Flags** (`config/cflags.txt`): as newlib-1.9.0's libm (`-D_IEEE_LIBM -fno-fast-math
  -fno-builtin`, the 1.9.0 `libc/include` and `gccinc`), and:
  - `-D_FLT_LARGEST_EXPONENT_IS_NORMAL -D_FLT_NO_DENORMALS`: the R5900's FPU has no
    denormals, infinities or NaNs. Sony's `machine/ieeefp.h` defined them for `__R5900`;
    public newlib has no R5900 section, so they are given as flags. Retail shows them:
    `__ieee754_sqrtf` tests `ix < 0x00800000` for zero and has no infinity test.
  - no `--assembler=`: these files match with the game's own assembler (binutils 2.10-ee),
    not the 2.9-ee one the rest of newlib needs (2.9 puts a `nop` after `mfc1`).
- tools/eecc.py gives the file's `-G0` to the assembler, as gcc does: a float constant is then
  built in a register (`lui`/`ori`/`mtc1`) instead of loaded from `.lit4`.

Not matching: `__ieee754_fmodf` (67/103 instructions; 85/103 with the 2.9-ee assembler).

Do not edit these files to change the code they compile to.
