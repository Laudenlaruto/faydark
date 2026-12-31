# libxml2 2.3.6 (vendored)

The game links libxml2 2.3.6 (`xmlCheckVersion` compares with 20306) in the `.srs` code
region: 865 functions from 20 of its source files (no nanoftp, nanohttp, xlink or trio).
These are the original sources compiled the way the game's developers built them, not
decompiled code. All 865 match (`config/decompiled.txt`). The 21 `UTF8_*` C++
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
  - `xpath.c`: 34 lines fewer above `xmlXPathCompareNodeSetValue` (a `#line` directive: every `__LINE__` its error calls pass is 34 lower in retail),
    and `xmlXPathEqualNodeSetFloat` declared `inline` (retail inlines it into
    xmlXPathEqualValues; without `inline` it is too big to be inlined unasked);
  - `valid.c`: `xmlGetDtdAttrDesc` declared `inline` (inlined into its callers);
  - `parserInternals.c`: `xmlInitParserCtxt` allocates 50 input and 40 space entries
    (5 and 10 in libxml2; the recorded maximums stay 5 and 10).
  - `sys/math.h`: `isinf` is a macro for 0 (xmlXPathFormatNumber has no isinf call).

## Layout pads

`pad/*.h` (`-include` in `config/cflags.txt`) are unused declarations in front of xpath.c (6), xpointer.c (4) and parser.c (70 functions, one
declaration 979 times and one long name). They stand in for header text of the original build that we do not have, and say nothing about what it was.

Why they matter: the compiler's garbage collector runs in the middle of a function once enough has been read (cc1 without `-quiet` prints where). A
field of recycled memory that is only half written then decides whether two loads change places. `xmlParsePI`, `xmlParseSystemLiteral` and
`xmlParseCDSect` have the right source, but come out exact only with the collector at the right place. The pads were found by search: for parser.c,
2 of 17,606 gave the whole file. Run such a search with the build's own path lengths and `ulimit -s unlimited`, or good pads look bad.

What does not help: the parser.c of any other CVS revision from January to June 2001 (2.3.6 is the best), and other line numbers. Declarations
inside the file do have an effect, but would be arbitrary edits of the original, so the pads in front are the only ones.

Do not edit these files to change the code they compile to.
