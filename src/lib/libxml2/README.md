# libxml2 2.3.6 (vendored)

The game links libxml2 2.3.6 (`xmlCheckVersion` compares with 20306) in the `.srs` code
region: 885 functions from 20 of its source files (no nanoftp, nanohttp, xlink or trio).
These are the original sources compiled the way the game's developers built them, not
decompiled code. 797 functions match (`config/decompiled.txt`).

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
  on `_ctype_ + 1`, `realloc` with `--wrap` like `malloc`.
- **Flags** (`config/cflags.txt`): as zlib (`-mcheck-zero-division -finline-functions
  -G0 -g`), and `--source-path=../ui/libxml/`: tools/eecc.py compiles each file as
  `../ui/libxml/<file>.c`, the path the original build used. `__FILE__` (in the internal
  error messages) is part of the retail data, and the path changes what the compiler
  allocates, which decides some functions' code.
- `config/extra.ld` names xmlmemory.c's static `block` (retail: `block_011B1E08`).
- `xpath.c`: one marked `#line` directive. The game's copy had 34 lines fewer above
  `xmlXPathCompareNodeSetValue`: every `__LINE__` its error calls pass is 34 lower in retail.

Not matching yet: 88 functions (about 74 KB), among them the two static `areBlanks`
(parser.c and HTMLparser.c), whose name the retail symbol table only has with an address.
Most of the rest are in xpath.c: strings 8 bytes off from retail (a different layout of
some function's string data), one call-scheduling detail (`dpadd` without its delay slot
filled), and `xmlXPathEqualNodeSetFloat`, which retail inlines into xmlXPathEqualValues.

Do not edit these files to change the code they compile to.
