# libgcc of GCC 2.95.3 (vendored: soft float and the C++ runtime)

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
## The C++ runtime (`gcc/cp`)

35 functions match from the files GCC links into libgcc for C++: `tinfo2.cc` (25: the `__tf*`
type-info functions of the built-in types, `__rtti_*`, `type_info::before`, `__is_pointer`),
`tinfo.cc` (5: `type_info`'s destructor and `==`, `__rtti_class`, `__rtti_si`, `__rtti_user`),
`new.cc` (`set_new_handler`) and `new1.cc`/`new2.cc` (`__builtin_new`, `__builtin_vec_new`,
`__builtin_delete`).

- `opnew.cc`, `opvnew.cc`, `opdel.cc`, `opvdel.cc`: one object per operator, as
  `gcc/cp/Make-lang.in` builds them (`-DL_op_new new1.cc`...). Ours define the macro and
  include the file.
- **Flags:** as above plus `-fno-fast-math -fexceptions`, `--source-path=../../gcc/cp/`, and
  `-include pre/cp.h`: `<string.h>` (the 2.96 compiler no longer declares `strcmp` by itself,
  which tinfo.cc relies on) and the malloc `--wrap` names.
- `__builtin_new` and `__builtin_vec_new` pass the address of an exception-table entry to
  `__rethrow`; tools/eecc.py gives each function its own copy of the entries it refers to.

Not matching, because the toolchain's 2.96 snapshot has other text: the dynamic-cast machinery
of tinfo.cc (`__user_type_info::upcast/dyncast/do_upcast`... where 2.95.3 has `dcast`),
`__dynamic_cast`, `__throw_type_match_rtti`, `operator delete[]` (retail calls
`operator delete`), and all of `exception.cc`, which the 2.96 compiler rejects.
Not tried yet: `gcc/libgcc2.c` (`__muldi3`, `__divdi3`, the exception runtime; it needs GCC's
generated target headers) and `gcc/frame.c`.

Do not edit these files to change the code they compile to.
