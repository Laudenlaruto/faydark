# libxml2 2.3.6 (vendored)

The game links libxml2 2.3.6 (`xmlCheckVersion` compares with 20306) in the `.srs` code
region: 865 functions from 20 of its source files (no nanoftp, nanohttp, xlink or trio).
These are the original sources compiled the way the game's developers built them, not
decompiled code. 862 functions match (`config/decompiled.txt`). The 21 `UTF8_*` C++
functions that the symbol map files under libxml2 (unit `srs/UTF8_charValid`) are a
separate UTF-8 helper, not part of libxml2.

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
- **The game's copy differed in a few places**, each a line marked "Faydark":
  - `xpath.c`: 34 lines fewer above `xmlXPathCompareNodeSetValue` (a `#line` directive),
    and `xmlXPathEqualNodeSetFloat` declared `inline` (retail inlines it into
    xmlXPathEqualValues; without `inline` it is too big to be inlined unasked);
  - `valid.c`: `xmlGetDtdAttrDesc` declared `inline` (inlined into its callers);
  - `parserInternals.c`: `xmlInitParserCtxt` allocates 50 input and 40 space entries
    (5 and 10 in libxml2; the recorded maximums stay 5 and 10).
  - `sys/math.h`: `isinf` is a macro for 0 (xmlXPathFormatNumber has no isinf call).
- **Layout pads** (`pad/*.h`, `-include` in `config/cflags.txt`): unused declarations in
  front of xpath.c, xpointer.c and parser.c. They stand in for header text of the original
  build that we do not have: which code a few functions get depends on what the compiler
  read before them (tools/fragile.py). The counts were found by search (`xpath` 6,
  `xpointer` 4; `parser` 70 functions, one declaration 979 times and one long name).
- `xpath.c`: one marked `#line` directive. The game's copy had 34 lines fewer above
  `xmlXPathCompareNodeSetValue`: every `__LINE__` its error calls pass is 34 lower in retail.

All functions match. `xmlParsePI`, `xmlParseSystemLiteral` and `xmlParseCDSect` were the last: two loads stood the other way round, with the right code.
The cause is the compiler's garbage collector, which runs in the middle of a function once enough has been read (cc1 without `-quiet` prints where). A field
of recycled memory that is only half written then decides whether two loads change places. So the header text in front of the file counts, and we do not have
the original's: the pad gives the same result, but says nothing about what that text was. What was tried before the pad was found:

- **Every CVS revision of the two files from January to June 2001** (libxml2's git history), each
  compiled in place of the 2.3.6 copy. The 2.3.6 release files (parser.c of 2001-03-26 `50582114`,
  HTMLparser.c `c86a4fae`) are the best: 114/117 and 50/51. The parser.c just before it
  (`04be4f51`) matches `xmlParseCDSect`, but loses xmlParseCharRef and xmlParseCharData, whose 2.3.6
  code retail has: the release's 4-line change moves xmlParseCDSect only through the layout (either
  half of it alone breaks it too). The parsing macros (NEXTL, CUR_CHAR, COPY_BUF) are the same in every
  revision up to 2001-04-29.
- **Line numbers do not matter** (a `#line` before the function, -200..+20 lines: no change).
- **Unused declarations inside the file do**: 5 in front of xmlParseSystemLiteral match it and
  xmlParseCDSect but break xmlParsePI, xmlParseAttributeListDecl and xmlParseReference. A search for a
  set of such pads might match everything, but they would be arbitrary edits of these files with nothing
  in retail behind them, so they are not made: the front pads (`pad/*.h`, through `-include`) are the only
  layout stand-ins. The game's copies differed inside (as xpath.c's did) in a way that cannot be known.

Do not edit these files to change the code they compile to.
