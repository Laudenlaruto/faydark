# LibTomCrypt 0.75: mpi.c (vendored)

The game links an early LibTomCrypt, compiled as C++. Its big number library, `mpi.c` by Michael J. Fromberger, is the original source here,
not decompiled code: 97 functions match (`config/decompiled.txt`).

- **Source:** tag `0.75` of https://github.com/libtom/libtomcrypt (the tar.gz GitHub makes of it). mpi.c is the same in 0.75 to 0.78.
- **Licence:** LibTomCrypt's manual (crypt.tex, "License") says of `mpi.c`: it "is copyrighted work but is free for all purposes". The headers are
  under its TDCAL license, which "grants the user unlimited distribution and usage (including commercial usage)".
- **Changed** (marked "Faydark" or seen by comparing with the tag): casts of `s_mp_alloc`'s result, which C++ needs; `MP_MACRO` and `MP_LOGTAB` off in
  mpi-config.h; `v` in mp_set_int is 32 bits wide.
- **`sys/`:** stand-ins for the C library headers (`toupper` is an inline function, as s_mp_tovalue shows). **Flags:** `config/cflags.txt`; XCALLOC and XFREE are `calloc` and
  `free` by name (sys/stdlib.h gives them the linker's `__wrap_` names): the compiler treats a call to them differently, which decides a branch in
  s_mp_mul_2 and s_mp_mul_2d.
- Not listed: s_mp_tovalue is in src/engine/mpi.cpp.
