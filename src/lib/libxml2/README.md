# libxml2 2.3.6 (vendored)

The game links libxml2 2.3.6 (`xmlCheckVersion` compares with 20306) in the `.srs` code
region: 885 functions from 20 of its source files (no nanoftp, nanohttp, xlink or trio).
These are the original sources compiled the way the game's developers built them, not
decompiled code. 851 functions match (`config/decompiled.txt`).

- **Source:** `libxml2-2.3.6.tar.gz` from https://download.gnome.org/sources/libxml2/2.3/
  (1,218,303 bytes, sha256 `634663bb53c46ca3fde80bcfbbbc9b083eff14f6f41397e7c142002d2929acff`,
  as published there). The 19 library `.c` files and `include/libxml/*.h` are copied unchanged.
  Licence: this version is "released under the LGPL or the W3C IPR, pick the one you want"
  (its README; later libxml2 versions are MIT). `COPYING.LIB` is the LGPL text it ships.
- **Generated headers**, written by hand instead of running `configure`, from what the
  retail code calls:
  - `include/libxml/xmlversion.h` (from `xmlversion.h.in`): version 2.3.6/20306; HTML,
    XPath, XPointer, XInclude and debug on; FTP, HTTP, SGML, iconv and trio off; no memory
    debugging.
  - `config.h`: the C headers newlib has; `isnan` but not `isinf`; no zlib (no gz* calls),
    no stat, no strdup. The game has no `snprintf`/`vsnprintf`: its libxml calls `sprintf`/
    `vsprintf` without the size, so `config.h` maps them.
- **`sys/`:** stand-ins for the C library headers (the zlib ones, extended): newlib's
  `stdin`/`stdout`/`stderr` through `_impure_ptr` (`_stderr` at 0x0C), its `ctype` macros
  on `_ctype_ + 1` (`toupper`/`tolower` too: retail encoding.c has no calls), `realloc`
  with `--wrap` like `malloc`. The port had no POSIX file layer or environment, and
  `unistd.h`/`stdlib.h` stub those calls the way retail shows: `read`/`write` give 0,
  `close` nothing, `getcwd` its buffer, `getenv` NULL.
- **Flags** (`config/cflags.txt`): as zlib (`-mcheck-zero-division -finline-functions
  -G0 -g`), and `--source-path=../ui/libxml/`: tools/eecc.py compiles each file as
  `../ui/libxml/<file>.c`, the path the original build used. `__FILE__` (in the internal
  error messages) is part of the retail data, and the path changes what the compiler
  allocates, which decides some functions' code. And `--assembler=ee-gcc2.9-991111`: it was assembled with
  binutils 2.9-ee, not the game's 2.10-ee, which leaves a call's delay slot empty after an
  instruction that uses a register loaded just before it (`ld s0; move a0,s0; jal; nop`:
  every soft-float call of xpath.c). `tools/get_compiler.sh ee-gcc2.9-991111` fetches it.
- `config/extra.ld` names xmlmemory.c's static `block` (retail: `block_011B1E08`).
- `xpath.c`: one marked `#line` directive. The game's copy had 34 lines fewer above
  `xmlXPathCompareNodeSetValue`: every `__LINE__` its error calls pass is 34 lower in retail.

Not matching yet: 34 functions. The sources are most likely a development snapshot between
2.3.5 and 2.3.6 (xpath.c's line numbers are 2 off from 2.3.5's, 34 from 2.3.6's, and
xmlXPathNextAncestor matches as 2.3.5 wrote it); the rest need that snapshot's text.

Do not edit these files to change the code they compile to.
