# Decompiling functions

## The compiler

The retail executable was built with **Sony's ee-gcc 2.96 (`2.96-ee-001003-1`)**
at **`-O2 -ffast-math -mno-check-zero-division -fno-exceptions`**, default
small-data threshold (`-G8`), as C++ with the GCC 2 ABI and RTTI on. Evidence from
the retail binary:
- no game-code division has the `beql`/`break 7` zero check GCC adds by default
  (the 156 that do are all in the Snowblind engine `.srs` module and the
  runtime/SDK/zlib/libxml/crypto libraries, built with different settings);
- `-ffast-math`: a bare `sqrt.s` after two `nop`s; without it GCC adds an errno
  fallback call;
- `-fno-exceptions`: `.eh_frame` and the exception tables cover only the GCC
  runtime, no game function (with exceptions on, every function that makes a call
  gets an FDE); most functions compile the same either way, which is why this
  showed late (cdProcess's `beqzl` needed it);
- RTTI stays on: the game has 370 `__tf` type-info functions and `__dynamic_cast`.) Established by compiling reconstructed functions with every candidate EE
compiler and comparing bytes (`tools/compiler_probe.py`):

| Compiler | `lumpInitNames` | `lumpHeaderSize` |
|---|---|---|
| ee-gcc 2.9-990721 | 4/13 | 3/8 |
| ee-gcc 2.9-991111 (and -01, a) | 8/13 | 3/8 |
| **ee-gcc 2.96** | **match** | **match** |

The 2.95.x packages are SN Systems Windows builds; the ELF's embedded
`/usr/local/sce/ee/gcc` paths point at Sony's Linux toolchain, so they were not
considered.

ee-gcc is a 32-bit Linux binary. `tools/ee-cc` runs it in a `linux/386`
container (Docker or OrbStack), mounting the repo at the same path:

```bash
tools/get_compiler.sh            # downloads ee-gcc2.96 from decomp.me's archive
tools/ee-cc -O2 -G8 -ffast-math -mno-check-zero-division -fno-exceptions -c foo.cpp -o foo.o
```

### Build families and where code goes

The retail binary keeps GCC 2's start-of-file markers (`gcc2_compiled.` with
`__gnu_compiled_c` / `__gnu_compiled_cplusplus`), so its 699 original source
files are known. `tools/tu_check.py` rebuilds them and records, per file, the
language, whether it has exception data and whether its divisions are checked;
it also checks the unit split and every decompiled file's flags and language
against them (it must report 0 conflicts). The files form build families, each
with its own directory and flag profile in `config/cflags.txt`:

| Family | Directory | Flags beyond the game's |
|---|---|---|
| Game code (C++ and a few C files) | `src/main/` | none |
| Snowblind engine (`.srs` module, `VI*` classes; src/engine/README.md) | `src/engine/` | `-mcheck-zero-division` |
| C libraries (Sony SDK, newlib, zlib, libxml2, crypto, network) | `src/lib/<library>/` | `-mcheck-zero-division` |
| GCC / libstdc++ runtime | `src/runtime/` | `-fexceptions -mcheck-zero-division` |

A C original stays C (a `.c` file); a library or runtime function never goes in a
game file. **Inline functions**: 668 retail functions (mostly empty virtual
defaults such as `GameObject::msg_run() {}`) were inline functions defined in
class bodies; GCC emits them in linkonce sections that the linker puts after all
the files. Define such functions inline in the class declaration in the header.

### Per-file flags (`config/cflags.txt`)

A few files of the original were built with an extra flag (so far: `resource.cpp`
without C++ exceptions). `config/cflags.txt` lists them, with the evidence;
tools/eecc.py adds them for that file (so the build, match.py and the permuter all
use them). `tools/flag_audit.py` tests flag variants against every NONMATCHING
draft: a flag that fixes drafts of one file and breaks nothing in it is a
candidate; record it in the progress log for a maintainer to add (the agent
can't edit config/cflags.txt).

### How a C++ file becomes part of the build (`tools/eecc.py`)

1. `ee-gcc -S` with the flags above (`-ffunction-sections`);
2. the assembly is split into **one `.s` per function**, each with its own
   jump tables (`.rdata`), float literals (`.lit4`) and short strings (`.sdata`);
3. `trunc.w.s` is rewritten to `cvt.w.s`: the R5900 has no TRUNC instruction,
   its CVT.W.S always truncates, and retail uses CVT.W.S for every `(int)f`;
4. each chunk is assembled by the toolchain's own `ee-as` (same delay-slot
   filling and macro expansion as Sony's build).

Only functions listed in `config/decompiled.txt` are linked, each at its retail
address; `tools/place_data.py` puts each function's data sections at the retail
data addresses (worked out from the relocations), on top of the disassembled
data, which holds the same bytes. So switches, float constants and casts to
`int` all match now, and a function that doesn't match yet simply isn't linked.

Each compile replaces the file's old objects, and it fails when a function
listed for that file in `config/decompiled.txt` is no longer compiled from it
(deleted by a rewrite, moved, renamed, or put inside `#ifdef NONMATCHING`): move
the entry with the function, or put the function back. The compiler-generated
destructor `_$_X`, type-info `__tfX` and vtable of a class are emitted only in
the file that defines the class's *key function*: its first virtual function
declared in the class that is not inline. Declaring a new virtual (an
override counts) above the one that used to come first moves them, or drops them
from the build when the new one isn't compiled yet: declare new members after
the key function (for the monsters and spells, `clone()`, defined in
`src/main/gameobject.cpp`).

## Workflow

0. Start the compiler container once per session: `tools/ee-cc-daemon start`
   (compiles drop from ~1 s to ~0.65 s; `tools/ee-cc` falls back to `docker run`).
1. Pick a function. `tools/show.py <mangled name>` prints its disassembly with
   string literals and demangled call targets inlined, and `tools/draft.py
   <mangled name>` gives an m2c first draft (`mipsee` target) to clean up into
   real types. Names are the real ones; [symbol-map.md](symbol-map.md) shows the
   class and unit.
2. Write C++ in the unit's file (e.g. `src/main/resource.cpp`, shared types and
   externs in `resource.h`). Check it with

   ```bash
   .venv/bin/python tools/match.py src/main/resource.cpp [name filter]
   ```

   It compiles exactly like the build (`tools/eecc.py`, with `-DNONMATCHING`
   so drafts are included), links each function alone at its retail address
   with its data placed and every other symbol resolved against the current
   build, and prints `OK` or a side-by-side diff.
   Stuck at a few instructions off (usually register numbering)? Try
   `tools/permute.py <src file> <mangled name> -j 8 --stop-on-zero`, which runs
   decomp-permuter on the function (C++ is handled with `PERM_PRETEND` typedefs
   plus the real header prepended at compile time; it compiles with the build's
   flags and the `cvt.w.s` rewrite). Only take a winner's change if it is
   something a programmer would write (see "Fake matches" below); permuter
   output often adds tricks that don't qualify; winners land in
   `build/permute/<name>/output-*`.
3. When it says `OK`, add the function to `config/decompiled.txt`
   (`<mangled name> <source file>`). Functions that don't match yet stay in the
   file inside `#ifdef NONMATCHING` (the matcher compiles them, the build doesn't
   link them anyway, the guard just documents the state).
4. `python3 configure.py --split && ninja`. The check must still say `OK`.
   `tools/progress.py` reports progress.

### Reusing upstream matches

The upstream Champions of Norrath repository uses a different source layout
and type declarations, so its C files cannot be copied directly into Faydark.
`tools/import_upstream.py` automates the safe part of reuse: it finds local
`NONMATCHING` drafts whose retail addresses are marked matched in an upstream
checkout, checks them with Faydark's matcher, and can promote only exact matches:

```bash
.venv/bin/python tools/import_upstream.py /path/to/champions-of-norrath
.venv/bin/python tools/import_upstream.py /path/to/champions-of-norrath --apply
```

The first command reports candidates without changing tracked files. `--apply`
removes guards only when every function in the guard was verified, adds those
functions to `config/decompiled.txt`, regenerates the split, and runs the full
retail-image check. If configuration or the build fails, the tracked source and
configuration files are restored. Drafts that do not yet exist in Faydark still
need to be translated into its C++ units; the tool does not blindly copy code
whose types or global declarations may differ.

The worker can also keep upstream candidates flowing to the existing unattended
decompilation agent. Its ten-minute runner refreshes the upstream checkout,
generates `build/upstream-candidates.md`, and runs the safe importer before and
after each agent run. The agent adapts listed upstream C into Faydark's units;
it still must pass Faydark's matcher and the full retail-image check. See
`tools/worker/README.md` for the worker's quota gates and pause controls.

String literals stay in the disassembled data for now and are referenced as
`extern const char D_xxxxxxxx[];` with the text in a comment; they move into
the source once a whole unit is done and its data is split out.

## Register allocation: asking the compiler (`tools/regalloc/rasolve.py`)

`.venv/bin/python tools/regalloc/rasolve.py <src> <mangled>` runs the real ee-gcc under
gdb (its cc1plus keeps symbols and stabs) and changes the order in which its local and
global allocators hand out registers, looking for the allocation that reproduces retail.
The knobs never go into the build: they tell you *what* the original allocation was.
Verdicts (the permuter farm records them too, `regalloc` in build/permute-farm/results.json):

- **exact**: an allocation order alone gives retail's bytes. The report names the
  variables and the registers they must end up in: change the source so GCC ranks them
  that way (table below).
- **partial**: registers explain part of the gap; fix the rest (order, structure) first.
- **none**: no allocation change helps: stop renaming and reordering variables, the
  difference is in statement order, structure, types or a missing inline.

How GCC 2.96 ranks pseudos (local: `qty_compare`, global: `allocno_compare`): roughly
`log2(refs) * refs / live length`, higher first; ties go to the pseudo created first
(parameters, then variables in order of first appearance). Levers in C:

| To give a variable an earlier choice | To give it a later one |
|---|---|
| use it more, or shorten its life (declare/compute it next to its uses) | reuse a long-lived variable for it, or extend its life |
| a dedicated short-lived temporary (`int t = a + b; f(t);`) | fold it into the expression (`f(a + b)`) |
| declare / first use it before the competing variable | declare / first use it after |

Every change is plain code (no fake-match constructs); check it with tools/match.py.

## Fake matches (not allowed)

A match has to come from source a programmer would plausibly have written: that
is what makes this source usable for the PC port. Code that exists only to steer
the compiler is a *fake match* and is not accepted:

- identity or no-op helpers and casts (`inline float same(float f) { return f; }`,
  `x + same(y)`), extra parentheses or blocks that exist only for the compiler;
- `do { ... } while (0)` wrappers, `if (0)` / `if (1)` blocks;
- `volatile` or `register` to steer register allocation (`volatile` where the original meant it is fine: see
  "When `volatile` is real" below);
- dummy variables, self-assignments (`x = x;`), meaningless temporaries;
- `asm("symbol")` labels for anything that has a C++ spelling (class static
  members are `class map { static int revealed; };`, methods are methods).
  Allowed only for retail data with no C++ name yet: compiler-local statics
  (`vatname.844`) and unnamed data (`trail_00780B00`), with a comment.

Natural variations are fine and often needed: declaration and statement order,
which variable holds what, `for` vs `while`, index vs pointer loops, `if`/`else`
order, splitting a computation into named steps, the `MIN()`-style ternary.

A handful of such constructs really were in the original: retail's instructions show them, and no plain source gives
those instructions (a flag tested with the same call on both sides, `add a2,zero,gp`, a direct copy of `$ra`). They are
listed one by one, with the evidence, in `tools/fakematch_exceptions.txt`. "It matches with it" is not evidence. Adding
an entry is decided on that evidence by the session that reviews and lands the work (the project owner's wish, 2026-12-28),
never by the unattended agent or a worker; until then the function stays in `#ifdef NONMATCHING`.

**Inferred functions.** For three functions several sources are exact and nothing in retail or the other builds tells which was the original:
`Player::Player`, `wallAndObjectSteering` and `VIRadialFloraSystem::Update`. The owner agreed on 2026-12-31 to take one source of each, marked INFERRED over the
function and listed in `config/inferred.txt`. They are built from `src/` but not counted as matched. This is not a way around the rule above: a new
one needs the owner's own agreement.

`tools/fakematch.py [files]` flags the mechanical cases. A function that only
matches with a trick stays in `#ifdef NONMATCHING` with a
`// FAKEMATCH: <the trick>` note, so it can be revisited.

## Matching notes: docs/matching-notes.md

What earlier runs learned about getting this compiler to produce retail's code (struct copies, `Point3`
constructors, loop shapes, register order, scheduling...) is in [matching-notes.md](matching-notes.md): one bullet
per lesson, each starting with its subject in bold. Search it for the construct a near miss is about rather than
reading it whole (`grep -n -i 'ternary' docs/matching-notes.md`, then Read around the hit).

## Float constants are literals

A float the assembler puts in the literal pool (.lit4/.lit8, 0x47FA00..0x48319C; `lwc1 $fN,-x(gp)` or `lui`/`lwc1`)
was a literal in the original. Declared as `extern const float D_0047F...` it becomes a variable, and GCC treats it
differently: it hoists or shares the load (a loop-invariant load moved out, one load for several switch arms, a load
pulled into a delay slot), where a literal is loaded at its use. That was the "loop-invariant float loads" puzzle.

- Write the literal; tools/place_data.py places the function's literal-pool entry at retail's address (an
  R_MIPS_LITERAL immediate is relative to the object's own gp, .reginfo's 0x4000).
- **GCC 2.96 truncates decimal float literals** instead of rounding: `1.7f` gives 0x3FD99999 (retail's value), the
  nearest float is 0x3FD9999A. So retail's constants read back as the obvious decimals: 0.32f, 1.7f, 0.01f. A value
  with no short spelling may be folded from an expression: D_0047FFB4 (1.4705882) is `/ (1.0f - 0.32f)`.
- tools/match.py does not compare the literal's bytes: only the full build does (`check.py` reports the byte at the
  literal's address).
- `tools/lit_convert.py` rewrites the literal-pool D_ symbols of drafts as literals and reports which drafts match or
  improve (`--apply` keeps them). Its first pass matched animAddOneShot, animGlobalSync, creatureBossHPScale,
  Creature::getSmartRandomDestination, Prop::msg_load and processAnalogInput, and improved 12 more
  (Player1::Player1 57% -> 96%, worldFindDoorBoundingBox 55% -> 98%).

## When `volatile` is real

`volatile` is a fake-match trick when it only steers the compiler, and the original's own code when the data
really changes behind the compiler's back. tools/fakematch.py accepts it in three places:

- **A cast to a hardware address** (0x10000000..0x12FFFFFF: EE I/O, VU memory, GS privileged registers), anywhere:
  `*(volatile int *)0x10000000` (timer 0's count), `*(volatile u_long *)0x12001010` (GS IMR).
- **Any `(volatile T *)` cast in the Sony SDK** (src/lib/sce), as eeregs.h writes register access
  (`*(volatile u_int *)&d->chcr`; src/lib/sce/README.md).
- **The declaration of a global listed in config/volatile_globals.txt**: data shared with an interrupt handler or
  another thread (the game has a GS interrupt, DMA-end handlers, timers, the texture decompression thread, the
  loading-screen thread...). A global goes there with its evidence, both of:
  1. what shares it (the handler or thread, and how it uses it);
  2. tools/volatile_audit.py: declared volatile in the files that use it, it fixes or improves drafts and breaks no
     matched function. A global whose volatile declaration breaks a matched function was not volatile.

Never: volatile locals (an unused `volatile int pad[2]` for a frame size), or `volatile` on literal-pool constants
(`D_0047F...`/`D_0048...` in .lit4: they were literals in the source, write them as such).

## A second checkout must have a path of the same length

The layout luck of GCC 2.96 (tools/fragile.py) reaches the checkout's absolute path: a clone at
`~/faydark-lib` built everything identically except xmlParseComment, htmlParseComment and
xmlParseAttributeListDecl (libxml2), which came out different; the same clone renamed to `~/faylibs`
(as long as `~/faydark`) matches. To work beside the unattended agent without sharing its tree, clone to a
path of the same length, symlink `iso`, `.venv`, `tools/compilers`, `tools/binutils`, `tools/ext` and
`tools/src` from the main checkout, and build inside the faydark-worker image with both directories mounted.

## How decompiled functions are linked

The source file is compiled once with `-ffunction-sections`. `gen_config.py`
cuts each run of adjacent decompiled functions out of the surrounding asm piece
(placeholder `build/src/decomp/*.o`), and `configure.py` replaces each
placeholder with the functions' own sections, every one 8-byte aligned the way
ee-gcc emits them (the asm pieces are linked with `SUBALIGN(4)`). Calls to
functions that are still asm are plain external references, so a unit can be
decompiled one function at a time.

## Towards a PC port

**Shift test (2026-12-31).** Linked with 920 paddings between its objects, everything stands at another address. That shows what the identical build cannot: addresses
that hide as numbers. They were corrected in `config/data_words.txt` (6,574 words, most of them switch tables and item flags), and two in C (a table's address written as
a text, `*(EquipMsgs *)"HHH"`: never write a value as a text because its bytes are printable). Left as they are: DNAS and the VU programs.

A Dusklight-style port needs the game logic as C++ but replaces the PS2
platform layer. In this executable that layer is well separated:

- **Rendering:** GS/VIF/VU1 code (`sceGs*`, `sceVif*`, `dma*`, the `.vutext`
  microcode, `draw*` and `VIRaster`) → reimplement on a modern API.
- **Input / memory card / disc:** `pad*`, `MC*` / `sceMc*`, `cd*` → SDL and
  the host filesystem (assets already readable with `tools/assets/`).
- **Audio:** `sound*` + IOP `SNDDRV.IRX` → software mixer playing decoded
  VAG/VAT streams.
- **Online (`RealmService`, `GenericAPI`, SSL, DNAS):** stub out.

Game code (`GameObject` → `Creature` → monsters, `Player`, skills, items,
world/route logic, Pawn level scripts) is what to decompile first; see the
class hierarchy in [symbol-map.md](symbol-map.md).
