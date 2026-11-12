# GCC's sources of 2000-10-03 (vendored: libgcc, the C++ runtime, iostream.cc)

The game's toolchain is Sony's ee-gcc `2.96-ee-001003`: a GCC development snapshot of
3 October 2000, not a release. Its runtime library is the text GCC's own history has on that
date. These files are from commit `7e51098e709b1248a2334b7a19b6d27e6ce88cfc` (2000-10-03
20:19 UTC) of https://github.com/gcc-mirror/gcc, unchanged, compiled the way that build compiled
them; they are not decompiled code. 276 functions match (`config/decompiled.txt`).
The downloaded set (50 files, 694,593 bytes) and its sha256 sums are in
`build/gcc-20001003-dl/SHA256SUMS` on the build server. Licence: GPL with the runtime exceptions
stated in the files (`COPYING`).

## What is here

- **`gcc/config/fp-bit.c`** (soft float, 12 functions): the EE has no double-precision FPU.
  Built one object per function, as `mklibgcc` does (`-DFINE_GRAINED_LIBRARIES -DL_addsub_df
  dp-bit.c`...), under the "GOFAST" names of `gcc/config/mips/t-elf` (`dpadd`, `dptoli`...).
  `dp-bit.c`/`fp-bit.c` are the files t-elf generates (a few `#define`s, then fp-bit.c: ours
  include it); `_addsub_df.c`... define the macros and include those.
- **`gcc/libgcc2.c`** (24 functions): the 64-bit arithmetic (`__muldi3`, `__divdi3`,
  `__moddi3`, `__udivdi3`, `__umoddi3`, `__floatdidf`, `__floatdisf`, `__fixdfdi`, `__fixsfdi`,
  `__fixunsdfdi`, `__fixunssfdi`), `__main`, and of the exception runtime (`_eh.c`)
  `__terminate`, `__throw_type_match`, `__get_eh_context`, `__get_eh_info`,
  `init_reg_size_table`, `eh_context_static`, `__eh_alloc`, `__eh_free`,
  `__get_dynamic_handler_chain`, `__sjpopnthrow`, `find_exception_handler`, `copy_reg`...
  One object per function (`_muldi3.c`: `#define L_muldi3`, `#include "libgcc2.c"`).
- **`gcc/frame-dwarf2.c`** (16 functions): the unwinder's FDE tables.
- **`gcc/cp`** (101 functions): `tinfo.cc` and `tinfo2.cc` (RTTI, `dynamic_cast`, the
  `__tf*` functions), `exception.cc`, `new.cc`, and `new1.cc`/`new2.cc` through `opnew.cc`,
  `opvnew.cc`, `opdel.cc`, `opvdel.cc` (one operator per object, as `gcc/cp/Make-lang.in`).
- **`libio/iostream.cc`** (119 functions): compiled like `../libio-2.95.3`, with its headers.

## Stand-ins and flags

- **`gen/tconfig.h`:** stands in for the target headers GCC generates when configured. Sony's
  port (`mips/r5900.h`) is not public; this has the few macros libgcc2.c and the frame code
  read. Retail shows them: the functions are `__muldi3`, not `__multi3` (32-bit words,
  `MIN_UNITS_PER_WORD` 4); the CIEs of the game's `.eh_frame` have mips.h's register
  numbering (return address column 0x40).
- **`gen/gthr-default.h`** (`-DHAVE_GTHR_DEFAULT`): stands in for Sony's thread header, written
  from what retail does: every lock is `WaitSema(__sce_eh_sema_id)`/`SignalSema(...)` (one
  kernel semaphore of the SDK, whatever the mutex), thread-specific data is
  `key_value[GetThreadId()]`, `__gthread_once` does nothing. With it the frame functions that
  lock, `new_eh_context`, `eh_context_free` and `eh_context_initialize` match.
- **`pre/cp.h`** (`-include` for `gcc/cp`): `<string.h>` and the malloc `--wrap` names.
- **Flags** (`config/cflags.txt`): `-mcheck-zero-division -G0 -g -fno-fast-math -DIN_GCC
  -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED`, `--source-path=../../gcc/`,
  `--assembler=ee-gcc2.9-991111` (but `_fixsfdi.c` with the game's own assembler: 2.9-ee puts a
  `nop` after `c.lt.s`, as in newlib's float libm); `gcc/cp` also `-fexceptions` and `../../gcc/cp/`.
- tools/eecc.py gives a function the exception-table entries its code refers to
  (`__builtin_new`), and splits link-once sections (the `__tf*` functions).

## Not matching

- `__pack_d`, `__unpack_d`, `__pack_f`, `__unpack_f`, `dpmul`, `dpdiv`: Sony changed them for the
  R5900's FPU (no rounding, no denormals, single precision without NaN or infinity). They are
  reconstructed by hand in `src/runtime/ee_fpbit.h`: the four pack/unpack functions match;
  `dpmul` and `dpdiv` are drafts, three branch-likely bits away.
- `__do_global_ctors`, `__do_global_dtors`, and of the exception runtime `__throw`,
  `__rethrow`, `throw_helper`, `next_stack_level`, `get_reg_addr`, `__sjthrow`,
  `__eh_rtime_match`, and of the frame code `decode_stack_op`, `execute_cfa_insn`,
  `__frame_state_for`: they read more of the real target headers.
- `eh_context_specific`: 33 of 34 instructions (a `bnezl` where we get `bnez`).
- `operator new[](size_t, void *)` matches but is not listed: it is the last function of
  `.text`, which tools/gen_config.py cannot cut out.

Do not edit these files to change the code they compile to.
