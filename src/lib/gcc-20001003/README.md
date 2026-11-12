# GCC's sources of 2000-10-03 (vendored)

The game's toolchain is Sony's ee-gcc `2.96-ee-001003`: a GCC development snapshot of
3 October 2000, not a release. Where the runtime's code is not GCC 2.95.3's text (see
`../gcc-2.95.3`, `../libio-2.95.3`, `../libstdc++-2.95.3`), it is the text GCC's own history
has on that date. These files are from commit `7e51098e709b1248a2334b7a19b6d27e6ce88cfc`
(2000-10-03 20:19 UTC) of https://github.com/gcc-mirror/gcc, unchanged; the downloaded set and
its sha256 sums are in `build/gcc-20001003-dl/SHA256SUMS` on the build server. Licence: GPL
with the runtime exceptions stated in the files (`COPYING`).

- `libio/iostream.cc`: all of its 119 functions in the game match, `endl` and `ends` included
  (2.95.3's copy has other text for those two). Compiled like `../libio-2.95.3` (same flags and,
  for now, its headers).

Downloaded and matching in tests, not vendored yet (they need more files of the same commit):
`gcc/longlong.h` (with it libgcc2's `__divdi3`, `__moddi3`, `__udivdi3`, `__umoddi3` match),
`gcc/config/fp-bit.c`, `gcc/libgcc2.c`, `gcc/frame.c`, `gcc/cp/*`, `libstdc++/std/bastring.*`.

Do not edit these files to change the code they compile to.
