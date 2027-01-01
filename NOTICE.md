# What belongs to whom

**CC0 covers only the work done for this project** (see [LICENSE](LICENSE)): the tools, the documents, and whatever in `src/` and `config/` is its contributors' own to give. It does not cover the following.

## The game and its closed libraries

*Champions of Norrath*, its code, story, names, pictures, music and trademarks belong to their owners. So do the closed libraries in the executable. The code for these was reconstructed from the published executable. Rights in the originals stay with their owners, and nothing here grants any.

| What | Where |
|---|---|
| The game and the Snowblind engine | `src/main`, `src/engine` |
| Sony's libraries for the PlayStation 2 | `src/lib/sce`, `src/lib/dnas`, `src/lib/newlib`, `src/runtime` |
| RSA BSAFE Crypto-C, and what RSA added to SSLeay | `src/lib/bsafe`, parts of `src/lib/ssleay-0.9.1b` |
| Logitech's libraries for USB sound and keyboards | `src/lib/lgaud`, `src/lib/lgcodec`, `src/lib/lgkbm` |

This project is not made, approved or supported by these owners. No data of the game is in this repository. You need your own copy.

## Open source libraries

These keep their own licenses. The README of each folder names the source and the changes.

| What | Where | Terms |
|---|---|---|
| GCC runtime, libio, libstdc++ | `src/lib/gcc-20001003`, `src/lib/libio-2.95.3`, `src/lib/libstdc++-2.95.3` | GPL with the exceptions in the files: `COPYING` in each folder |
| libxml2 2.3.6 | `src/lib/libxml2` | LGPL or the W3C license: `COPYING.LIB` |
| newlib | `src/lib/newlib-*` | `COPYING.NEWLIB`, and the notices in the files |
| SSLeay | `src/lib/ssleay-0.9.1b` | `COPYRIGHT` |
| GSM 06.10 | `src/lib/gsm-1.0` | `COPYRIGHT` |
| zlib 1.1.4 | `src/lib/zlib` | the notice in `zlib.h` |
| LibTomCrypt, with MPI by Michael J. Fromberger and AES by Brian Gladman | `src/lib/libtomcrypt-*`, `src/engine/mpi.cpp` | free use: the README files there |

## Other decompilation projects

| What | Where | Terms |
|---|---|---|
| Parts adapted from [eqoa-decomp](https://github.com/DabDavis/eqoa-decomp) at commit e803a6a | some of `src/engine` | MIT: [LICENSES/eqoa-decomp-MIT.txt](LICENSES/eqoa-decomp-MIT.txt). Its later versions are under the AGPL: nothing may be copied from those |
| The [Champions of Norrath decompilation project](https://github.com/ensapra/champions-of-norrath), a reference for some functions | some of `src/main` and `src/engine` | MIT for its contributors' own work: [LICENSES/champions-of-norrath-decomp-MIT.txt](LICENSES/champions-of-norrath-decomp-MIT.txt). Reconstructed game code is not covered by it |
