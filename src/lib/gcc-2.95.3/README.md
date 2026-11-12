# libgcc of GCC 2.95.3 (vendored: the soft-float library)

The EE has no double-precision FPU: GCC's `fp-bit.c` does that arithmetic, under the "GOFAST"
names (`dpadd`, `dpsub`, `dptoli`...). This is `gcc/config/fp-bit.c` of GCC 2.95.3, unchanged,
built the way `gcc/config/mips/t-elf` builds it. 11 functions match (`config/decompiled.txt`):
`dpadd`, `dpsub`, `dpcmp`, `litodp`, `dptoli`, `dptoul`, `dptofp`, `__make_dp`,
`__fpcmp_parts_d` (from `dp-bit.c`) and `fptodp`, `__make_fp` (from `fp-bit.c`).

- **Source:** `gcc-core-2.95.3.tar.gz` from https://ftp.gnu.org/gnu/gcc/gcc-2.95.3/ (8,896,721
  bytes, sha256 `56811ee60990b4660d54c2a66f5e0253a487e330ee53b499d8a565882ff16ef7`). Licence:
  GPL with the libgcc exception stated at the top of the file (`COPYING`).
- **`gcc/dp-bit.c`, `gcc/fp-bit.c`:** the two files GCC's makefile generates (a few `#define`s
  in front of fp-bit.c). Ours include the file instead of holding a copy of it.
- **Flags** (`config/cflags.txt`): `-mcheck-zero-division -G0 -g` (t-elf: `-G 0`),
  `--source-path=../../gcc/` and `--assembler=ee-gcc2.9-991111`.

Not matching: `__pack_d`, `__unpack_d`, `__pack_f`, `__unpack_f`, `dpmul`, `dpdiv` and
`_fpadd_parts` (147/149 instructions). Retail's are shorter and sit in other places than this
file's order gives: the toolchain's GCC is a 2.96 snapshot of late 2000, whose fp-bit.c was
rewritten in parts (and split per function). `NO_NANS`/`NO_DENORMALS` do not explain them.
Not tried yet: `gcc/libgcc2.c` (`__muldi3`, `__divdi3`...; it needs GCC's generated target
headers), `gcc/frame.c` and `gcc/cp` (exceptions, RTTI, `new`).

Do not edit these files to change the code they compile to.
