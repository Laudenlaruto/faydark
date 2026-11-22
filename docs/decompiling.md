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

`tools/fakematch.py [files]` flags the mechanical cases. A function that only
matches with a trick stays in `#ifdef NONMATCHING` with a
`// FAKEMATCH: <the trick>` note, so it can be revisited.

## Matching notes for this compiler (learned on the resource unit)

- **Allocation:** objects are built with placement new in blocks from the pools,
  `new (blockAlloc(sizeof(T))) T(...)` (placement `operator new` is `throw()`, as in
  `<new>`). Its signature in the asm: a `beqz` on the block before the constructor
  runs, and no exception cleanup path.
- **`delete this` / `delete p`:** a virtual call to vtable entry 0x08 (the destructor,
  GameObject's first virtual) with 3 as its argument (the GCC 2 "free it" flag).
- **Implicit copy constructors copy member by member, scheduled by type:** the order
  of the loads and stores reflects the member types (type-based alias analysis), so a
  copy that won't schedule like retail means a member's type is wrong (an `int` that
  is really a pointer, padding that is really fields).

- **Return types of callees matter.** Declaring `scePrintf` as `void` (as Sony's
  `<sceprint.h>` does) and `engineSyncVBlank` as returning `int` changed which of
  `v0`/`v1` a following load used. If a reload after a call is in the wrong
  register, check the callee's declared return type first.
- **Consecutive stores come out rotated:** for a run of independent stores the
  last one in the source is emitted first. Write them in the order
  `retail[1..n], retail[0]`. For 4–5 stores it's quicker to brute-force the
  permutations with the matcher.
- **Search loops over a struct array with a `short` key** (`playerGetSkillRank`): write them with an index off a local struct
  pointer (`g->skills[i].id`). The pointer-walk form (`for (s = g->skills; s->id != -1; s++)`) keeps the key in a register as
  `lhu` + `sll/sra`, retail reloads it with `lh` at every test.
- **Retail recomputing `base + p * size` for some accesses and copying it for others**: spell the first access as
  `table[p].x`, the middle ones through a local `T *g = &table[p]`, the last as `table[p].y` again (`playerCanBlock`).
- **Find-attribute loops** (`lh type; bne; ... lh value; 4 iterations; 0 when absent`) are the inline `getAttribute(d, type)`
  of item.h; use it instead of writing the loop (`recomputePaperDollModifiers`, `playerRegenerateHealth`).
- **Indexed loops**: `for (i = 0; i < n; i++) e[i]...` produces the pointer-copy
  and count-down code GCC's strength reduction leaves behind; a hand-written
  pointer loop does not match.
- **Call arguments are evaluated right to left**, so "strlen before the pointer
  arithmetic" means the pointer was assigned inside the argument list.
- `switch` cases are laid out in source order; `if (!found) {...} else {...}`
  vs. the reverse changes branch-likely usage.
- `*(int *)0 = n;` is the game's assert idiom (crash into the debugger).
- Exceptions are off (see "The compiler"). Code written to dodge exception
  cleanup regions (e.g. `throw()` added only so callers get no cleanup) is no
  longer needed; a `throw()` on placement `operator new` still matters, it is
  what makes GCC null-check the result.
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

- **Condition shapes:** `if (f & 0x20) { if (!(f & 0x40)) ... }` on the raw flag word gives two `andi` +
  two branches; locals like `int s = f & 0x40` or `&&` merge them into `andi 0x60`.
- **`movz` vs branch:** to get a branch over `li a2,imm` / `move a2,a1` before one `jal` instead of a
  `movz`, write the call twice (`if (c) x = f(a, K); else x = f(a, r);`); cross-jumping merges the tail.
- **Float constants:** write them as literals (`0.32f`), not `extern const float D_xxxx;` for a constant in
  .lit4/.lit8 (see "Float constants are literals"). `extern const float` is right only for real data (a table,
  a variable another file writes).
- **Float stores in runs:** compute all differences into locals, then store them (stores through a pointer
  to a local force reloads of the source Point3, which is how retail's reloads appear).
- Prefer early `return 0/1` over a `result` variable when retail sets `v0` in branch delay slots.

## More matching notes (run 4)

- **Save/load helpers** (`msg_save(char *buf)` returning bytes written): advance the *parameter* and subtract a
  saved copy: `char *start = buf; *(int *)buf = x; buf += 4; return buf - start;`. Advancing a copy instead lets
  GCC fold the result to a constant. For `msg_load` write the increment first and read `((int *)buf)[-1]`.
  Loads that are stored into a narrower field (sb/sh) come out as `lbu/lhu` here but `lb/lw/lh` in retail: still open.
- **GCC 2 vtable slots**: the byte offset of virtual number `i` (0-based) is `8 * (i + 1)`; a call through slot
  `s` is `lw v0,0x48(this); addiu v0,v0,s; lh a0,0(v0); lw v1,4(v0); jalr v1; addu a0,this,a0`. Skills keep their
  vptr at `this+0x60`.
- **`div`/`divu` blocked**: retail has no zero-divisor check (`beqzl/break 7`); tools/eecc.py's `DEFAULT_CFLAGS`
  does not pass `-mno-check-zero-division`, so functions with integer `/` or `%` do not match until it does.
- **Store runs**: with N independent stores the emitted order is a fixed permutation of the source order (6 stores:
  emission = source [0,5,1,4,2,3]); when stuck, try the other orders of stores that share a register.
- **Function-local statics / compiler-named data**: `extern int x asm("complainFrame.672");` links to the retail
  symbol. Static members are `_3map$revealed`-style symbols.
- **One-liners**: `grep -A3 "^glabel NAME" asm/main -r` shows the whole body of a 8-byte function in the `jr ra`
  delay slot (see docs/progress-log.md, run 4 part 10); `grep "type:func size:0x8$" config/symbol_addrs.txt`
  lists ~1000 of them.

## More matching notes (run 5, small functions)

- **Early-return shapes**: `if (a && !b) return 1; return 0;` gave `beql ... move v0,zero` like retail where
  `if (!a) return 0; return !b;` did not (commanderValid, haveRoom-style). If a null path returns the pointer itself in
  retail (`beqz v1,end` with v0 untouched), write `if (!o) return (int)o;` (amxGetHitPoints).
- **Operand order of `==`** shows up in `beq` operands: `d == slots[i]` vs `slots[i] == d` (inventoryItemCheckSlot).
- **Loop over an array of structs**: `SoundSlot *s = &list[i]; if (s->f < v) s->f = v;` keeps the member offset in the
  loads (retail), `list[i].f` folds it into the pointer start (soundLock).
- **Stores through a pointer after a load**: GCC reorders independent gp stores; the emitted order is fixed by the
  scheduler, not by source order, once a store sits in a branch/jal delay slot. 4 stores: emission is
  [s3,s0,s1,s2] (Wheel::Reset); 5 stores: [s0,s1,s4,s2,s3] (Web ctor).
- **gp-relative `int` accessed as a byte**: `pauseStack[pos] = gamePause;` with `extern int gamePause` loads `lbu`
  (narrowed) and `gamePause = 1` stays `sw`; declare the variable with its real width.
- **`extern T a[N]` with the real size** is needed for non-gp arrays whose indexed store should fill the delay slot.
- **Not linkable** (tooling): addresses >= 0x01000000 (VI*/srs code), linkonce template instantiations, functions whose
  retail end is not 8-aligned and are followed directly by another function (e.g. commandQueueEmpty). `grep` the
  name in config/decompiled.txt first: some small functions were done in earlier runs.
- Classes in a scratch/stub TU can be written as stand-ins with only the fields used (`char padXXX[0x..]`); an empty
  base class costs 4 bytes of offset, so subtract 4 when deriving from a body-less stand-in.

## More matching notes (run 6)

- In `tools/match.py` output the left column is retail, the right one is ours.
- `new T(...)` emits an EH cleanup (`__builtin_delete`, `__rethrow`) that retail lacks when it did
  `blockAlloc` + constructor by hand: use `p = (T *)blockAlloc(n); if (p) new (p) T(...)` with `static void *operator new(unsigned, void *p) { return p; }`.
- Function-local statics (`static char *tab[9] = {(char *)D_...}`, `static HaloDef halos;`) link onto the retail
  `name.NNNN` symbols (data is placed from the relocations), so no `asm()` label is needed.
- `x[n - 2]` / `x[n - 1]` (base and length separate) matches where `end = x + n; end[-2]` does not: GCC
  rematerialises `x + n*2` on the later paths exactly like retail.
- A zero-extended 32-bit compare (`lwu`) comes from an inline helper returning `long long` from `*(unsigned *)p`.
- Two inlined copies of the same loop (a constructor) differ in register order unless the second loop uses its own
  counter variable.
- Stores of the last element of a list entry: try all six source orders (they give 60-75 of 83 matching words).

## More matching notes (run 7)

- **Operand order of a float add/mul**: GCC canonicalises `a + b` and `b + a` to the same code. Routing one operand through
  an identity inline (`inline float sameFloat(float f) { return f; }`) swaps it: found by the permuter's `inline_fn`
  (getAttackBonus). Try it first when only a commutative operation has its operands swapped.
- `tools/permute.py` prints thousands of "internal permuter failure" lines; look for `score = 0` and read only
  `build/permute/<name>/output-*/source.c` from line ~490 on (the file is padded with blank lines).
- A language/kind dispatch with two special cases and a default laid out as "case A, case B, default" is a `switch`
  (compares are emitted 3 then 4 even when case 4 is written first). Separate arms that each make the same call
  (`if (g == 1) f(0, k); else if ...`) avoid the `movz` selects GCC makes from `a = cond ? c1 : c2`.

## More matching notes (run 8)

- **n8n candidates match on instructions, not on relocations**: check string/global references against the asm (`tools/show.py`)
  when integrating; a made-up literal still "matches". Replace candidate raw offsets with named header fields, and pull
  helper `inline`s (like `distSq(Point3 *, Point3 *)`) over: the by-pointer inline was needed to match, the open-coded form was not.
- **Subclass fields past a partial base**: `Creature` is declared only up to 0x380 and subclasses (Scorpion...) place their own
  fields after `sizeof(Creature)`, so don't append fields to `Creature` itself; use a subclass (`PlayerCreature`) and cast.
- **A struct's address is taken => its zero fields are not folded**: retail's `off = {0,0,h}; at.x = pos.x + off.x` keeps the
  `+ 0.0` add because `off` lives in memory (dropItem/dropTreasure); open-coded zero constants get folded.
- An 8-byte item "attribute" is `{type, value, v1, v2}` from description+0x24; reading the second/third values uses
  `(&attr.value)[k]`.

## More matching notes (run 9, Creature)

- **Build a by-value `Point3` argument field by field** (`Point3 from; Point3 *pf = &from; pf->x = pos.x; from.y =
  pos.y; from.z = pos.z + 13.0f;`) instead of `Point3 from = pos; from.z += 13`: the struct copy makes GCC hoist `&pos`
  into a callee-saved register for the whole function (persue2: 207 -> 278 aligned).
- **`fabsf(sqrtf(x))`** is `sqrt.s` + `abs.s`; `inline float fabsf(float)` in creature.h.
- **A float `0.0f` stored with `swc1 $fN`** (rather than `sw $0`) means the zero lives in a local `float zero = 0.0f`;
  the constants then compete for $f registers (`rasolve` reports "`zero` first").
- **`if (c) better = 1; if (better) ...`** gives retail's `li v1,1` + `beqzl` for "is this candidate better".
- **Subclasses and constructors**: declaring a constructor on `GameObject`/`Creature` makes GCC 2 reject the
  implicit constructors of subclasses that only have declarations; also declare an (undefined) default constructor.
- **Virtual call vs member call**: a `jalr` through vtable slot `8*(i+1)` is a virtual (here slot 0xA0 = `isEnemy`);
  declaring it virtual in the base is what changes the code from `jal` to the vtable sequence.

## More matching notes (run 10, Creature)

- **Pointer-for-x pattern**: when retail loads/stores the first field of a local vector through a register
  (`lwc1 $f1,0($s3)` while y and z use `sp+n`), write `Point3 *pd = &d; pd->x = ...; d.y = ...; d.z = ...`
  (numInRegion, sendAlertMessage box fill, creatureSlamEffect). `sendAlertMessage` matched with exactly the
  numInRegion fill: `lx/ly/lz` temporaries, then `plo->x`, `plo->y`, the `hx/hy/hz` temporaries, `lo.z`, `phi->x`...
- **`Point3 v = {0.0f, 0.0f, 0.0f};`** gives retail's float-zero stores through a pointer; a `Point2 v = {0, 0}` (or an
  array `= {0, 0, ...}`) is turned into a `memset` call: assign pointer elements/fields one by one instead.
- **Take `&local` where it is first used** (`Point3 *pb = &b3;` right before `pb->x = ...`): taking all the pointers at
  the top makes GCC compute them early and keep them in callee-saved registers that retail does not use
  (setDirLight: 13 -> 69 aligned). Likewise keep a call result in a local (`float ax = icos(az);`) when retail stores
  it only after the next call.
- **Copies of a by-value struct**: passing the function's own by-value `Point3 pos` to several calls reuses one copy; an
  inline helper taking `Point3 pos` by value makes a fresh copy per call (frame +0x50). Repeated blocks that retail
  duplicates per branch (dropTreasure's boss drops) are a statement-block macro in the source.
- **`(int)eRand() % n`** is the signed `div`; `eRand() % n` (unsigned) gives `divu`.

## More matching notes (run 14, Creature::draw)

- **Operand order of a float add without an identity helper:** give the sum its own variable
  (`float sum = a * b * x + x; x = sum;`) instead of `x = a * b * x + x`; that put the product first in the
  `add.s` (item::getAttackBonus, previously a FAKEMATCH draft). Try this before `sameFloat`.
- **A local alias of a member changes callee-saved numbering:** `AnimationState *anim = (AnimationState *)animation;`
  at the top gave different `s6/s7/s8` than writing the cast at every use (568 -> 597 aligned).
- **Locals that are passed by address to `sscanf`:** five separate `int`s, not `int v[5]` (the array is padded and
  moves the spill slots 12 bytes; 597 -> 607). `= {0, ...}` initialisers become `memset`; assign one by one.
- **`lwu` in a condition:** `(*(long long *)&field & 0xFFFFFFFFLL)` gives retail's `lwu`; a cast to `unsigned long long`
  or a bit-field gives `lw`. `(*(long long *)p & -0x100000000LL)` gives `ld` + `li -1; dsll32; and`.
- **A `nop` left in a branch delay slot** (retail) vs a filled one: a `volatile` global reproduces the `nop` but also
  reloads it per use, so it is not the cause; unexplained for `lightSetColorScale(D, D, D)` in draw.
- Loop-invariant float loads (`scale = D_x` in a conditional chain inside a counted loop) are hoisted by this GCC
  even for non-const globals; retail loaded them in place. Unsolved.

## More matching notes (run 18, GameObject clones)

- **`clone()` recipe**: `new (blockAlloc(sizeof(T))) T(*this)` with the fields after 0x4C declared in order and width.
  A `Light light;` member (light.h: 0x3C bytes, inline copy constructor) reproduces the "copy 0x3C bytes, test
  next/prev, clear, `lightAdd`" block; a mid-constructor `_vt$10Projectile` store means `: public Projectile`; a `jal
  ListHead::ListHead` is a `ListHead` member; `ldl/ldr` (8 bytes) + `lw` (4) is a `Point3`, a lone `ldl/ldr` pair a
  `Point2`; a `lbu/sb` loop of 4 passes is an `unsigned char[4]`.
- **Pointer or int?** The implicit copy constructor's load/store schedule depends on member types: a word field that
  retail copies "late" (Sparks `fA0`, IceBall `fA0`, Root `fB0`) is a pointer in the class (`GameObject *`), not an
  `int`. When a clone is one swapped pair away, try pointer types on the late-copied fields before anything else.
  A 0x48-byte aligned `ld/sd` loop is a struct containing `long long w[9]` (WeaponRack); a class-level
  `operator new(unsigned, void *)` removes the null check (don't declare one in clone classes).
- **The full build can fail where tools/match.py says OK**: see the "Build fragility" paragraph in the 2026-10-30
  progress-log entry (`compareStatePackets` grows by 4 bytes depending on the layout of unrelated definitions in
  src/main/gameobject.cpp/.h). Check `compareStatePackets` in build/SLUS_205.65.map when a clone addition breaks `ninja`.
- Unlisted functions of a unit must stay under `#ifdef NONMATCHING` (draft classes too, when the build is fragile).

## More matching notes (run 24, clone functions)

- **A clone that is 85-95% aligned and the right size is a member-type problem.** The implicit copy constructor copies
  member by member and schedules the loads and stores by type (pointer, int, float and a struct each behave
  differently). Before anything else, change the *kind* of the fields that retail copies out of source order: a resource
  that looks like an `int` is really a pointer (`_modelHeader *`, `_texture *`), or the other way round (CosmeticProp's
  `f58`). Try one field at a time and watch the aligned count; a wrong pointer makes it drop by 10-20.
- **Data copied as one block (`ld`/`sd` loops, or `ldl/ldr` groups with an alignment test) is a struct member**, not
  loose fields or an array (an array member copies with an index loop): PhProp's body block at 0x190 is a 0x98-byte
  struct, and with it all PhProp subclasses clone with `new (blockAlloc(sizeof(T))) T(*this)`.
- Subclasses whose base declares a constructor need an (undefined) default constructor in the base
  (`PhProp();`, `MissileWeapon();`) before the derived implicit copy constructor compiles.

## More matching notes (run 25)

- **Retail recomputes `array + index * size + const` at every access** when the source indexes the array each time
  (`partners[n].isLocal`, `partners[n].f44D6 = 1`); a local `NetPartner *p = &partners[n]` makes GCC fold and share the
  address instead. When a diff shows `mult` + `addiu v1,a0,<field>` repeated, drop the pointer (netKickPlayer).
- **An inlined string-key lookup that has the key's length as a constant** (`strncmp(..., 4)`, no `strlen`) comes from a
  *macro* taking the literal, not from an `inline` function (the argument is a parameter there, so `strlen` stays a
  call). With the macro the literal is merged into one string like retail's D_00483AE8; `-fwritable-strings` is wrong
  (it keeps one copy per use).
- A stack `PlayerGold`-style array element touched as `(who * size + 0x130) + base` with two fields at +4/+8 is a nested
  struct at 0x130; GCC folds field offsets into the symbol (`player+8`) when the same element is addressed through
  separate fields instead.

## More matching notes (run 26)

- **A constant that retail keeps in one register and we load twice** (`li a3,3` used as the `divu` divisor *and* as an
  outgoing argument): check whether the call really takes that argument. `sprintf(name, fmt, n % 3 + 1, 3)` with a
  one-`%d` format loads the 3 twice; `sprintf(name, fmt, n % 3 + 1)` leaves the divisor in `$a3` and matches (the
  two PhProp constructors). The same goes for a value in `$a3` after a `jal` whose delay slot stores it (the new
  seed in Projectile::move): it is a leftover register, not an argument.
- **A same-size near miss that differs only in the order of a few stores** in one straight-line stretch (Creature
  constructor: heading, spells, flags, damageTaken, speedScale, fE4) is found at once by a `PERM_LINESWAP` hint over
  that stretch, although the unhinted whole-function permuter ran 7 minutes without a result.
- `Projectile::move`, `GameObject::genericMove`: reaching `pos`/`delta` through `Point3 *` locals improves the
  alignment (160 -> 175/268) but enlarges the frame by 16 bytes; retail's frame has no slot for them.
- Slot 0x88 of the vtable is a per-class virtual (Trigger::objectInside(GameObject *), Projectile's hit-effect getter
  without argument); the shared declaration on GameObject forces an `$a1` that retail does not set
  (AnimatedMissile::msg_run, 130/134 aligned).

## More matching notes (run 28)

- **Why member types steer a copy constructor:** loads from the source object may move above stores to the new object
  only when the two members' alias sets differ (different base registers, so the compiler cannot prove they are apart).
  `int` and `unsigned int` share a set; a pointer, an `enum`, a `float` and a short each have their own. So you can find
  which members are "odd" from the retail load order alone: a load that retail hoists above earlier stores has a
  different set from those stores. On Creature this gives `routeSideFlag` (0x2E0) = pointer or enum, and `chunkSet`,
  `createdFrame`, `f0FC` (0xF4/F8/FC) = one shared pointer type (enums, even one shared enum, do not reproduce it): with
  both, `Cat::clone` is 339/351 and only the register numbers of one `ldl/sdl` run differ. Those members are used as
  plain ints in the matched functions, so their true type is still open (see the note above `Cat::clone`).
- `flags & 1` on an `unsigned char` field adds a redundant `andi 0xff` (C++ folds `(x & 1) != 0` to a bool); a plain
  `char` field (it loads with `lbu` in this compiler too) does not. `if (c) x = A; else x = B;` keeps retail's branches
  where the ternary gives `movz`. A copy loop from a global with an unfolded `addiu reg,reg,0x34` comes from a local
  pointer to the global indexed with `[13 + i]`.
- A local struct that has an inline constructor (`PlayerGold me;` with `InvSlot()` members) emits the constructor's
  clearing loops at the declaration point: retail's three nested 64-slot loops in `netStartNetworkGameInit` are exactly
  that, and the struct copy afterwards uses `ld/sd` only when the struct has an 8-byte member.

## More matching notes (run 30)

- **`Point3` has constructors** (`Point3()` and `Point3(x, y, z)`, item.h). Retail builds points that way: a constant
  point handed to a base constructor (`GameObject(Point3(0.0f, 0.0f, 0.0f), 0, 0)`) is stored straight into the
  outgoing argument slot, and `return Point3(a, b, c);` writes into the return buffer (`ef1Noisev`) where a named local
  or a helper returning a filled-in `Point3` adds a 12-byte copy. Products kept as `Point3 a(p0->x * h, ...)` locals
  take stack slots with `mov.s` copies like `evalHermite3D`'s. The body assigns x, y, z in that order (the scheduler
  reorders the stores). Use it before assuming a missing Point3 copy is a type problem.
- A farm "clean" result is a lead, not a patch: re-run `tools/match.py` after applying (the `Trigger::Trigger` one did
  not reproduce, `Player1::Player1`'s did improve: declaring the flag first, `(unsigned)syncRand() % n` for `divu`).

## More matching notes (run 32)

- **`dsll32/dsra32/xori 1/andi 1` + `bnez` on a 64-bit mask** is `int skip = !((int)mask & 1); mask >>= 1; if (!skip) ...`
  (modelGetNmTri, modelGetBoundingBox); `if ((int)mask & 1)` or `== 1` compile to `andi` + `beqz`.
- **Copy constructors with a big block member** (AnimationState): `*this = other;` for the header, then per slot
  `if (!cond) x = 0; else {...}`; the frame state's first word must be a pointer type, not `int` (alias set), and the
  0xF00-byte tail one struct member (`struct { int w[0x3C0]; }`) to get the runtime-alignment `ld/sd` vs `ldl/sdl` loops.
- A float compare branch `c.lt.s` + `bc1t` comes from `if (x < 0.0f) continue;`; `if (!(x < 0.0f))` gives `c.le.s` + `bc1f`.
- Indexing `ranges[i]` / `ranges[i + 1]` in a counted loop keeps `i` counting up (retail) where a moving pointer lets GCC
  count down; `base + n * 52` operand order (`addu v0,s2,v0` vs `addu v0,v0,s2`) of the first use stayed unexplained.
- Retail reloads thread-shared globals and keeps stores out of delay slots exactly as `volatile` would: they were
  volatile (see "When `volatile` is real").

## More matching notes (run 33)

- **Re-shape a long-standing near miss after the upstream C** before anything else: `modelSetScissor` (14/20 for two runs)
  matched at once once the doubled `x2` lived in its own variable (`int w = x2 << 1; ... scx2 = w;`) instead of being
  clamped in place; the upstream's variable structure often carries the register allocation.
- **Queue/ring entries**: when one retail function appends fields at `entry + 0x28` and another tests the same field, put
  the complete entry in the header (`RouteQueue`: world, from, to, radius, buffer, flag, `ListHead` at 0x28, f2C). The
  `worldPlotRoute*` twins then differ only in one constant and match first try; `listOnewayLink(&entry.list, &obj->list00,
  obj)` is the object link, `obj->msg_route(0)` (vtable offset 0x38) is the queue-full fallback.
- **`short`-typed loop data** `(users + 1)` truncation: `users = (short)(users + 1)` gives the `sll 16 / sra 16` pair of
  `worldAddToPaths`; the count-up/clamp pair of `worldRemoveFromPaths` is the same with `> 0` and `- 1`.
- **`(char)(sign ^ 1)` indices** come from `box[0][s[0] ^ 1]` with `s` a `signed char *`; no explicit cast is needed.
- **Chained float zero stores** (`a->x = a->z = a->y = 0.0f`) make GCC load 0.0 into an FP register and store it with
  `swc1` where separate `a->x = 0.0f` statements give `sw zero`.
- GS packet builders (texture/font draw functions of cacheClear and fontStringSize) write their words in strict source
  order through freshly computed `glistp + n` addresses; plain stores get scheduled freely here, so none of them matched
  without `volatile`. Look for that pattern before spending time on one.

## More matching notes (run 34, worldInitWorld)

- **A loop over a table of structs: write it indexed, and put the field retail stores first first.** GCC's strength
  reduction picks the address of the first memory reference in the loop as the induction pointer, so
  `worldAnimation[i].f28 = 0; worldAnimation[i].active = 0;` gives retail's pointer at `base + 4` (the lower field) with
  the other store at `+0x24`, where a `WorldAnim *a; a->active = 0; a->f28 = 0; a++` walk (or the other store order)
  folds the offset into the symbol. `worldClear` matched with it.
- **Chained zero stores in the other direction**: `outMin->x = outMin->y = outMin->z = 0.0f` stores x, z, y (the chain
  evaluates right to left, the scheduler then reorders); `x = z = y` and `y = z = x` give other orders.
- **Two values that differ only in one operand and share a load** (`worldClipCubeToFrustum`: the plane distance for the
  near and far corner): keep the shared term in a local (`float pd = pl->d; d = pd; d += ...; e = pd; e += ...`), else GCC
  loads it twice. A sign pointer that retail starts two bytes into a table is `base + 2` with `[-2]`, `[-1]`, `[0]`
  indices (`base` kept as its own pointer); loop increments in `for (...; s += 3, pl++)` set the order of the two adds.
- **An unused local array can give retail's stack frame** (`worldClipCubeToFrustumOnce`: `float v[3];` unused gives the
  `addiu sp,-16` retail has and matches exactly); it is a dummy variable, so the function stays NONMATCHING with a
  FAKEMATCH note.

## More matching notes (run 35, worldInitWorld drafts)

- **An explicit-stack tree walk** (worldPrecacheWorld, worldDrawWorld; the water/collision walks are the same): retail's
  `li s7,1 ... addiu s7,s7,-1` prologue and `bgtz s7,loop / addiu s7,s7,-1` tail are `int sp = 1; while (sp-- > 0) { e =
  &stack[sp]; ...; sp += 2 /* two children */ or sp += 1 /* one */ }`. A `do { e = &stack[--sp]; } while (sp > 0)` form
  compiles differently.
- **`float box[3][2] = {{a, b}, {c, d}, {e, f}};` as a local** gives retail's "store the six floats into a staging area, copy
  with ldl/sdl into the real array" before the call (assigning the six elements one by one does not).
- **Spelling `waterPatch[i].field` every time** (no `WaterPatch *p = &waterPatch[i]`) is what makes retail reload the global
  pool pointer each iteration and step an offset induction variable (worldRunWater: 101 -> 147/316 identical).
- **Naming constants shared by several calls** (`float nearZ = 18.0f, farZ = 1800.0f;` used by three matMake*ViewMatrix calls)
  changes the float registers they get: worldSetViewMatricies went from 137 to 145/149 aligned; naming only one of them or the
  1.0 was worse. Check it before reaching for a permuter run when constants sit in the wrong registers.
- **Loop bounds computed once into locals** (`int xmax = hx + cells + 1;` before the loops) brought the three height-grid scans
  from 129/112/111 to 187/149/154 aligned; `y * width + x` written in the body (not a running `cell += width`) keeps the
  outer counter counting up like retail (worldReset's route grid loop).
- **`Point3 *pa = &at; pa->x = ...; at.y = ...; at.z = ...`** (run 10) fixed worldFindClosestDoor outright (72 -> 77/108
  identical, same size); the same idiom for worldCanPass's `dir` and `move` brings its size close but costs alignment.

## More matching notes (run 36, ParticleDef and engine)

- **Handle lookups** (`P_SetTrailColor`, `P_HideTrail`, `P_ExtendTrail`, `P_MoveLightning`, `P_OpenParticleSystem`...): `unsigned char
  slot = id; T *p; if (arr[slot].id == id) { p = &arr[slot]; ... }`. Testing through the array element and taking the pointer
  inside the `if` gives retail's copy of the handle (`move a2,a0`) and of the slot pointer.
- **A constant held in a register by retail** (`li v1,5; slt v0,v1,s2; movn s2,v1,v0`): a named local (`int maxDepth = 5;`), not the
  literal (`slti 6` + `movz`).
- **Byte-store runs are emitted [last, rest in order]**: to get retail's order, put the field it emits first at the end of the source.
- **Engine vectors**: read box/vector components through `operator[]` (`max[0]`) rather than `.x`: retail then spills `this + 12/16/20`
  and walks arrays with one pointer (VIBBox::Transform, VIFrustum::Cull). Reuse one local (`VIVect4 v; v = v * m;`) rather
  than building a `VIVect3(...)` temporary per call (8 extra frame slots). Copy through `Set(a.x, a.y, a.z)` when retail
  reads straight off `this` (VIFrustum::CalcPlanes); `e1 = b; e1 -= a;` rather than `e1 = b - a` (a temporary).
- `tools/match.py`: the left column is retail; in the header line the first size is ours, the second retail's.
- **Tail calls (`j` instead of `jal` + epilogue)** need the call written as `return f(...);`, even in a `void` function
  calling a `void` one (`inventoryAdjustSkill`, `inventoryDraw`); a bare `f(...);` at the end is not turned into a sibling call.
  Put the branch that ends in an ordinary call last and test its opposite first (`if (rank <= 0) { return a(); } b();`).
- **Inventory slots**: retail reads the three inventory pages through a view that starts 8 bytes before the item
  (`PlayerGold::invEntries(page)`, entry at +8, quantity at +0xC); the loops of `playerGetPotionsLeft` and `playerAmmoRemaining`
  match only that way (GCC then keeps the +8 in the load offsets). The page walks with `used` at +0x1200 of the page
  (`queryInventoryItem`, `inventoryGetItemIndex`) use the plain `pages[k].slots[i]` and a pointer stepped by 0x1208.
- **Positions as `pos + off`** (vec.h `operator+`): the temporary `off` then lives in memory like retail's (`maybeDrawMultiPlayerMarkers`).
- cc1plus can ICE (`reload_cse_simplify_operands`, `final_scan_insn`) on a 0x40-byte block copy (`descList[i] = *(ParticleDesc *)...`)
  depending on the text before it; such a function goes to isolated.cpp (`tools/fragile.py` shows nothing, the compile just fails).

## More matching notes (run 37, ShopDaemon)

- `type_info::operator==` returns `bool` and `operator!=` is inline (`return !(*this == other)`, as in libstdc++ 2.95): a
  `typeid(*a) != typeid(*b)` is then `__eq__` + `xori v0,v0,1` + branch on the value (countItems, AnimatedMissile::msg_collision).
  With an `int` operator== and a declared `!=` it is a `__ne__` call or a folded `beqzl`.
- `(a & X) || (a & Y)` on a local is folded into one mask test; reading the same global field twice (`netLocalPad[p].buttons`
  in both operands) keeps retail's two `andi`/`lui+and` tests. Likewise `x != 2 && x != 3` is one `(x - 2) < 2` range test unless
  the two reads are different trees (`s->f4C` and `shop[p].f4C`: same address, retail's copy of the pointer in between).
- A multiplication or division that is loop-invariant written *inside* the loop (`alpha += per * (float)step`) is hoisted by
  GCC after the loop's entry test, as retail has it; a precomputed `delta` local is hoisted before the test.
- Reuse a parameter as the loop variable (`while (y0 != y1) ... y0 += step`) when retail copies the argument register to a saved
  register right at the start.
- A double that retail loads with `lui`/`ld` from .rodata was a literal in the source (`* 13.723`); `extern const double` is
  addressed off $gp. (A float read off $gp is the variable.)
- Local callee definitions placed *before* their caller in the file can change the caller's delay slots (`bnezl` -> `bnez`
  in ShopDaemon::msg_run): `tools/match.py NAME` still said OK; only the full build showed it. Define callers first.
- `bool == true` gives `xori v,x,1` + movz, `bool != false` a bare movn; retail's `xori v,x,0` + movn (msgShopBuy, commaString)
  is still unexplained.

## More matching notes (run 38, Player and inventoryLoad)

- A short counted loop over a global array written `for (int i = 0; i < 2; i++) arr[i].f = c;` is what gives retail's counter set
  *after* the hoisted constants (`li a2,2; li a1,320; ...; li v0,1`) and the reversed `bgez` loop; the same loop with a hand-stepped
  pointer (`s++`, `i--`) loads the counter first (inventoryInit).
- `int n = 1; if (k == 8) n = MIN(..)` and `if (k != 8) n = 1; else n = MIN(..)` are different trees: the first has retail's
  branch-likely with `li n,1` in the delay slot (dropItem).
- Inline expansion of `strcpy(dst, "literal")` is reproduced with `memcpy(dst, D_xxx, len + 1)` on an `extern const char D_xxx[]`
  (unaligned `ldl/ldr` + tail bytes), `strcpy` stays a call when the source is a variable (playerRecallSpell).
- `player[i].savedPos = objectFindEmptySpot(...)` (the by-value Point3 result assigned straight into the field) gives retail's
  stack slots (result at sp+0, argument copy at sp+0x10, temporary copy at sp+0x20); a named `Point3 spot` local changes them.
- Player::msg_hurt is fragile to *any* new declaration in `class Player` (it matches in 7 of 8 layouts: tools/fragile.py); a draft
  of a Player method must be written as a free function until msg_hurt is moved out of the way. To measure such a draft add the
  declaration and rename the function temporarily (tools/match.py needs the real mangled name), then undo both.
- **Out-parameter helpers** (playerDrawWeaponEffects): when retail reads a local right after a call that filled it through its
  address (`lw a1,16(sp)`), write the per-slot code as `static inline void load(..., T **out)` that only *writes* `*out`, and read
  the function's own local afterwards. Reading `*out` inside the helper reloads through the pointer register; locals declared
  inside an inline helper get their own stack slots per expansion (frame too big), locals written out per branch share one name
  buffer (frame too small).
- **Repeated `player[slot].field` (no `PlayerGold *g`)** is what retail has in playerDamageHandler (482/509 vs 390/503 with a
  local pointer), while playerDrawWeaponEffects and playerAttackEnemy keep `&player[slot]` in a register: check both forms.
- `at = &pos; if (flags & 0x200000) at = 0;` gives a `movn`, the ternary `flags & m ? 0 : &pos` a `movz` (playerAdvanceAnimation).
- `x += roundHalf(x * k)` for the pair damageMin/damageMax: retail loads the second operand right after the first sum, ours one
  instruction earlier (playerRecomputeDamage 435/439, playerAttackEnemy's slam bonus): still open.
- A new field name in `PlayerGold` (net.h) shifts the symbol hash order of every file that includes it: `getMoveDir` and
  `displayWeight` of shopdaemon.cpp had to move to isolated.cpp.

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
