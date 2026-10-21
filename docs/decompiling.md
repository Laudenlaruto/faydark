# Decompiling functions

## The compiler

The retail executable was built with **Sony's ee-gcc 2.96 (`2.96-ee-001003-1`)**
at **`-O2`**, default small-data threshold (`-G8`), as C++ with the GCC 2 ABI.
Established by compiling reconstructed functions with every candidate EE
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
tools/ee-cc -O2 -c foo.cpp -o foo.o
```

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

   It compiles with ee-gcc 2.96 `-O2`, places every function at its retail
   address against the symbols of the current build, and prints `OK` or a
   side-by-side diff. ~3 s per run.
   Stuck at a few instructions off (usually register numbering)? Try
   `tools/permute.py <src file> <mangled name> -j 8 --stop-on-zero`, which runs
   decomp-permuter on the function (C++ is handled with `PERM_PRETEND` typedefs
   plus the real header prepended at compile time); winners land in
   `build/permute/<name>/output-*`.
3. When it says `OK`, add the function to `config/decompiled.txt`
   (`<mangled name> <source file>`). Functions that don't match yet stay in the
   file inside `#ifdef NONMATCHING` (the matcher compiles them, the build doesn't).
4. `python3 configure.py --split && ninja`. The check must still say `OK`.
   `tools/progress.py` reports progress.

String literals stay in the disassembled data for now and are referenced as
`extern const char D_xxxxxxxx[];` with the text in a comment; they move into
the source once a whole unit is done and its data is split out.

## Matching notes for this compiler (learned on the resource unit)

- **Return types of callees matter.** Declaring `scePrintf` as `void` (as Sony's
  `<sceprint.h>` does) and `engineSyncVBlank` as returning `int` changed which of
  `v0`/`v1` a following load used. If a reload after a call is in the wrong
  register, check the callee's declared return type first.
- **Consecutive stores come out rotated:** for a run of independent stores the
  last one in the source is emitted first. Write them in the order
  `retail[1..n], retail[0]`. For 4–5 stores it's quicker to brute-force the
  permutations with the matcher.
- **Indexed loops**: `for (i = 0; i < n; i++) e[i]...` produces the pointer-copy
  and count-down code GCC's strength reduction leaves behind; a hand-written
  pointer loop does not match.
- **Call arguments are evaluated right to left**, so "strlen before the pointer
  arithmetic" means the pointer was assigned inside the argument list.
- `switch` cases are laid out in source order; `if (!found) {...} else {...}`
  vs. the reverse changes branch-likely usage.
- `*(int *)0 = n;` is the game's assert idiom (crash into the debugger).
- The C++ default (exceptions on) must stay: `-fno-exceptions` changes code.
  The `.eh_frame` the compiler emits is discarded at link, as the original did.
- The `nop`s before short backward branches are the compiler's R5900
  short-loop workaround, not something to reproduce in source.
- A value and something derived from it often live in separate variables in
  the original (`dot = strrchr(...); if (!dot) return 0; ext = dot + 1;`),
  which changes register choice compared with reusing one variable.
- Inline helpers change register allocation even for one-line expressions:
  rounding written as an `inline int sectorAlign(int)` matched where the same
  expression written in place did not. If registers are shuffled, try moving a
  natural sub-expression into an inline function (the permuter's "inline_fn"
  hints at this). Inline helpers must live in the header for tools/permute.py.
- Some functions contain inlined copies of other functions of the same file
  (lumpLoad has lumpQuery's loop, lumpLoadAsync has cdWait and cdLoadAsync)
  although those are ordinary global functions. Neither an `inline` helper nor
  a macro has reproduced them exactly yet.

## How decompiled functions are linked

The source file is compiled once with `-ffunction-sections`. `gen_config.py`
cuts each run of adjacent decompiled functions out of the surrounding asm piece
(placeholder `build/src/decomp/*.o`), and `configure.py` replaces each
placeholder with the functions' own sections, every one 8-byte aligned the way
ee-gcc emits them (the asm pieces are linked with `SUBALIGN(4)`). Calls to
functions that are still asm are plain external references, so a unit can be
decompiled one function at a time.

## Towards a PC port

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
