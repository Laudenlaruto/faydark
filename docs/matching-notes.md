# Matching notes

Lessons on getting ee-gcc 2.96 to produce retail's code, as the runs learned them (newest sections last). Each
bullet starts with its subject in bold. **Search, don't read it whole**: `grep -n -i '<construct>' docs/matching-notes.md`
(`Point3`, `ternary`, `struct copy`, `switch`, `register`, `float`, `loop`, `inline`, `static`...), then Read around
the hits. New durable lessons go at the end of the newest section or in a new `## More matching notes (run N, unit)`
section, one bullet each, subject in bold first.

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
- **`div`/`divu`**: retail game code has no zero-divisor check (`beqzl/break 7`); the game is built with
  `-mno-check-zero-division` (since 2026-10-24), so integer `/` and `%` match. Notes older than that which call a
  function blocked by division are stale: retry it. The engine and the libraries keep the check (docs/decompiling.md).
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
- **Not linkable** (tooling): functions whose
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

## Monster draw/save/load (21:20 run)
- **msg_save/msg_load style**: `char *start = buf; buf += Creature::msg_save(buf); *(int *)buf = X; buf += 4; ...; return
  buf - start;`; msg_load uses `buf += 4; v = *(int *)(buf - 4);` chains.
- **msg_draw of armed monsters**: `fxRunWeapon(&attack, (_modelHeader *)tbl[n].anim, (fxWeaponState *)fxState, pos, heading,
  (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, scale, 0)`, then `draw(...)`, then
  `modelDrawAttachment` per gear piece. `resources[n].anim` sits at `n*8+4`; the texture is the next entry (Skeleton),
  +7 (Goblin) or +17 (Orc).
- **Named tables**: use the names of config/symbol_addrs.txt (`goblinWeaponResourceMap`, `skeletonResMap`); `D_xxxx` names
  are undefined references in match.py.
- **By-value Point3 parameters** are passed by invisible reference: no extra Point3 local.
- **"atanhi sits at 0x47caf0, bitoff 3880 bytes shorter" meant nothing** (fixed 2026-12-13): retail has two static `atanhi`
  symbols 3880 bytes apart and tools/check.py printed that line on every failure. Ignore it in old notes and log entries:
  no function is "blocked by the data layout", float literals or jump tables. An identical function that fails the build has
  one of two causes, and both are now named for you:
  1. *A wrong constant.* tools/match.py compares the function's literals and jump tables too ("code identical, but N word(s)
     of its data differ", with both values), and `ninja` prints `wrong data: .lit4 of <function>`. Our compiler truncates
     decimals, so spell the literal slightly above retail's value (1/14400 is `6.944444e-05f`, 1/57600 `1.736111e-05f`), or
     it is simply another number (SuperOrc::setState had 0.3 for 0.1 in one case).
  2. *Its declaration changed another function*: header fragility, next entry. The victims are in the `MISMATCH` list.
- **Header fragility** (a declaration that "breaks the image"): two causes, both fixable, so never keep a matching
  body as a comment for this reason.
  1. *The class's key function moved.* Its vtable, `_$_X` and `__tfX` are emitted with its first non-inline virtual
     function declared in the class. Declare new members after the one that came first (`clone()` for most monsters
     and spells, defined in gameobject.cpp). A class with no virtual at all (`class Innoruuk : public Creature {}`)
     gets its `__tfX` in every file that uses `typeid` of it; its first virtual decides the one file from then on:
     move its `__tfX` entry in config/decompiled.txt there. The build names the entry that lost its object.
  2. *A function elsewhere was matched by luck* (CSE hashes symbols by the address of their name, so new names in a
     shared header change it): the build names the function that changed size ("X sits at ... instead of ..."; the
     function before it is the one that changed). Move it out of reach of the shared headers: to the end of
     src/main/isolated.cpp, or, when it needs declarations that file already has differently, to a small file of
     its own with minimal stand-in declarations (src/main/creaturepoke.cpp, goblindraw.cpp, jumpgateload.cpp).
     `tools/fragile.py` does not always flag these (it varies the file's own text, not the headers): trust the
     build's message. Only that function moves; the declaration you were adding stays where it belongs.
  NPC::msg_save, MummyKing::bSpawnSnake, Innoruuk::msg_draw, SuperOrc::msg_draw, Goblin::msg_moveCollision and
  AntQueen::loseBodyPart were kept as notes for this; they all matched once declared (2026-12-05), after moving
  `strticmp` to isolated.cpp and Creature::msg_poke and Goblin::msg_draw to their own files. Old notes blaming
  `msg_poke__8Creaturei` growing 8 bytes predate that: retry them.
- **Compare chains**: retail's `kind == 0`, `kind == 1`, ... branches match separate `if / else if`; `||` merges into
  `sltiu` and `switch` makes a jump table.
- **Distance squared** matches through `Point3 *a = &pos; Point3 *b = &o->pos;` and then `a->x - b->x`.
- **Editing decompiled.txt**: when removing a line with Edit, include its newline in the old text, or the next line joins it.
- **Unrotated pointer loops**: Orc::addCommander (retail enters its `i < 20` loop through `b`) stayed a note; the pointer
  and index forms all rotate. Orc::deleteCommander (`for (i = 0; i < 20; i++)` over the static list) matched at once.
- **Signed vs unsigned counter**: `signed char *c; c[off]--` gives `addiu -1`, an unsigned one `addiu 255`. Load the
  null-tested pointer through a raw cast before computing the ListHead pointer to get retail's register order.
- **match.py columns**: the left column is retail.
- **Negative or odd float literals**: the compiler truncates the decimal. For retail's printed value (rounded to 10 digits) write
  a value just above its magnitude, still below the next float: `-2.6469669342042f` for C02967E8, `1.9999799729f` for 3FFFFF58.
- **By-value class with a destructor goes by reference**: `~Point2() {}` (not a copy ctor) reproduces retail's Point2 argument and
  its return copy via ldl/ldr.
- **Narrowed byte loads (lb/lw + sb becoming lbu)**: store through an `int` temporary (`int a = *(int *)(buf - 4); ...; f = a;`,
  or `int a = ((signed char *)buf)[-1]; ...`). Fixed JumpGate::msg_load and MaleDarkElf::msg_load; the same shape gave retail's lw.
- **Retail `goto retry` loops, tail calls**: `return voidcall();` reproduces a tail-called void function.
- **Mangled `A215`** means `char[216]`; sizeof(MGInst) is 0x70E4.
- **Large constant memcpy** (0x1E0 bytes) is expanded inline by the compiler (ldl/ldr loop); retail calls memcpy, so
  jumpGateLoad stays a draft. Static no-argument members mangle as `__3map` here, but retail has `__3mapv`.

- **Float literal bits ("loader image differs ... bitoff is 3880 bytes shorter", 0 differing bytes)**: not a tooling bug: a literal whose truncated bits differ from retail's pool entry (e.g. 7.29167e-05f gives ...DA, retail ...DB; 0.03333333f gives ...87, retail ...88) makes place_data drop the pool. Read the `li.s` values in build/src/main/<unit>/<fn>.s against asm/data/main/lit4.lit4.s and respell (7.29167005e-05f, 0.03333333135f). Fixed initAnimation, runAnimation, HateProjectile::msg_draw.

## More matching notes (run 2026-12-05 07:30, monster units: Mummy, SeaMonster, Gnome, Cyclops)

- **monsters.h declarations and `Creature::msg_poke` (+8 bytes, "msg_getPokeName sits at ... instead of")**: adding a member function to a class in monsters.h can lengthen msg_poke. Vary the declaration, not the code: named vs unnamed parameter, position in the class. `Cyclops::dropItem(int which)` placed before `clone()` built; `(int item)` last, `(int)` last and `(int)` first did not.
- **`#if 0` for NONMATCHING blocks under match.py**: match.py defines NONMATCHING, so a draft constructor whose declaration is not in the class breaks the whole file ("prototype does not match any in class"). Switch that `#ifdef NONMATCHING` to `#if 0` while testing another function in the file, then restore it before ninja.
- **Jump-table functions have empty m2c drafts**: write from `tools/show.py`, read the table in asm/data/main/rodata.rodata.s (`grep -A20 'dlabel jtbl_XXXX'`). `resources[i].anim` is `lw 8*i+4(res)` off 0x24($s), so 0x1C is res[3], 0x84 is res[16], 0x3C+8n is res[7+n]. Float constants `D_0048xxxx` are in asm/data/main/lit4.lit4.s; write them as literals.
- **Zero `Point3` argument**: `move2(Point3(0.0f, 0.0f, 0.0f))` per call reproduces one 32-byte stack slot per call; separate named locals did not.
- **Case order can matter in a setState/msg_run switch**: gcc cross-jumps shared tails, so the source order of cases decides which tail survives (GnomeNavigator::setState needed case 10 before case 9).
- **Read a field directly where retail reloads it**: a local copy makes gcc keep the value in a register (SeaMonster::msg_run state 8 needed `!(animation.status & 0x10)`, not a cached status).
- **Cross-jumping of identical `setState(n)` tails (Gnome::msg_run, open)**: retail keeps each `lw vptr; b tail; li a1,n` apart and shares only the final virtual call; ours merges whole identical tails. The else-if chain, `||` and early `break` all gave the merged form.
- **main/Container msg_run drafts (2026-12-11)**: `sqrtf(distSq(&a, &b))` is a 3D distance, `dist2D` a 2D one; `(int)eRand() % 0x10000` gives the signed modulo, `(float)(int)(eRand() % 1000)` a plain cvt.s.w; `if (homing) {...} if (!homing) x /= 5;` as two ifs gives retail's bnezl shape; fields retail loads with `lb` need `signed char`; virtual slot +8 is the destructor (`if (this) delete this`). Hoisting a constant load out of a clamp (OniBall) or the item descriptions to function scope (Chest::msg_poke) made the alignment worse, not better. permute.py cannot set up a file that contains a `static` at file scope (base.c syntax error), so those near misses stay manual.
- **Random unit-vector rejection loop (Cyclops::generateDust, open)**: the AntWave form (`(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f`, do-while) matches the maths; frame size needs a pointer alias for the by-value Point3 copy and the count as `do { i++ ... } while (i < 50)`. Retail also holds a second alias of the velocity (s6) that we fold into one.
- **Nop-padded short loops in the memory card code (open, 2026-12-11)**: retail pads short `bnel`/`bnez` loops (the 4-byte alignment loops in MC_NetPack, the search loops of convertIndiciesToPointers, the three-pass `0x5DBE` advance in getPackChecksum) with three nops before the branch, and keeps an empty counted loop alive. Our compiler emits neither for the same C; no flag was found in build.ninja or eecc.py. This blocks MC_NetPack, getPackChecksum and convertIndiciesToPointers; a guarded `do { } while` does reproduce the post-`blez` pointer setup of the loops themselves.
- **Engine double-math units (VIQuatD, VIMatrix44D, VIMatrix33): `.set nomove` solves the libcall `nop`s.** Retail's `jal dpmul; nop` / `jal sin; nop` slots are unfilled because that module was assembled without gas's delay-slot filling (GCC itself never fills them; gas `-O2` moves the previous instruction in). A file-level `__asm__(".set nomove");` right before a function reproduces it (`#define NOMOVE` in viquatd.cpp), per function (each function is assembled as its own chunk). Put it OUTSIDE the function: inside, the volatile asm is a scheduling barrier and changes the prologue. `.set noreorder` and `.set nobopt` do not work. Matched with it: all of VIQuatD but operator*/UnitRotate. Zero stores that retail hoists above the first libcall (`x = 0.0;` before `double h = ...`) are source order.

- **VIMatrix44D / VIQuatD pointer hoisting (soft-float doubles).** Retail keeps row/element addresses in saved registers across the libcalls. A pointer declared BEFORE the first sin/cos/sqrt/atan2 call (`const double *p2z = &row[2].z, *p2x = &row[2].x;`) becomes a saved register (ConvertToEulerZXY, ConvertToEulerXYZ with `&row[0].y`, ConvertFrom with `&v.y/&v.z`); declared after, it stays a temporary. Declaration order sets the order of the `addiu`s. In the Zero/Translate/Scale/Rotate* family: `double z = 0.0;` puts the zero in v0; row pointers `r1,r2,r3` are declared up front (Translate/Zero: r3,r1,r2); identity stores go through `&row[1].y` and `&row[2].z`. The scheduler emits the last source store of each row first, so write row 0 as y,z,w,x and rows 1..3 as x,y,z,w to get x,y,z,w / w,x,y,z. Retail inlines Zero's 16 stores into Translate/Scale/Rotate*; repeat the body. A pointer like `&row[0].z` computed before the zero stores makes GCC fold the store through it: declare it just before the identity stores. The GNU named-return extension (`return r` in the signature) compiles but does not give retail's store-at-end schedule (VIQuatD::operator*).

## FireBeetle unit
- A ctor that calls another class's ctor (FireFly -> FireBeetle) needs real inheritance; do it only under NONMATCHING and keep the build-visible class on Creature.
- A `switch` we compile emits its own .rodata jump table; tools/place_data.py puts it at retail's address, so it never shifts the image
  (loseBodyPart, Ant::setState and SuperOrc::setState are linked that way).
- Random point in a unit sphere: do { v = 2*(int)eRand()/65536 - 1 per axis } while (|v|^2 > 1); the same idiom as in antqueen.cpp and container.cpp.
- Local `short c[4] = {...}` initialisers from constants matched and did not shift the image.

## AutoProp unit (run 9)
- Key function rule: a class's dtor and typeinfo are emitted where its first non-inline virtual is defined. Never list an
  implicit dtor symbol (`_$_15AutoContainerLP`) a second time: ninja fails with "defined as an output multiple times".
- A `throw()` `operator new` gives the null check after `new` (AddParticle). `asm("__11ParticleDef")` labels let a call go to a
  mangled symbol when the class layout does not fit (ParticleDef overlaps the Light).
- By-value Point3 params go through a pointer to a stack copy. Building the argument as `Point3 p(a, b, c)` forces both trig
  results to be computed before the stores (this fixed the float register allocation in AutoProp::msg_run).
- AutoChestLP::msg_poke needs the stores in order particle, f60, fA0 (ints before the char) so one constant 1 is shared.
- Retail player loops hold a slot pointer (`base + (i * 0x5DB0 + 0x5570)`) and re-read `*slot` on each use; an `int h` local
  (not `unsigned short`) gives the `addiu -0x4000` form; `*(char *)&bUnsignedField` gives `lb` instead of `lbu`.
- A short colour store sequence is hoisted by the scheduler, so source order does not control it (AddParticle ctor 85/90).
- A `#define` for a member read through a cast keeps retail's repeated `lw`; a reference local caches the address in a register.
- AutoObject::msg_draw stays 16 bytes too large, but not from stack-slot order (that equals retail): ours spills a pointer to
  400(sp) where retail keeps &pos in s7, the shadow record in fp and the animation in s5; not fixed.
- AutoPropLP::msg_run matched after many variants. What mattered: window tables as `LPWindow win[40]` members indexed
  `[i * 10 + st]` (not a hand-kept k += 10 counter, which merged the two induction variables), `parts[i]` instead of a slot
  pointer, `int st = state` read inside the loop after the guards, `lo > hi` operand order, and `Point3 at, dir` declared at
  function scope so the by-value copies get the slots above them.
- ~AutoPropLP matched by making `AutoProp::~AutoProp` `inline` in autoprop.cpp only (retail folds the door release into the
  derived dtor there, while GothTrap's dtor still calls the out-of-line copy); defining it inline in the header shifts GothTrap.
- Permuter limits: VIMatrix33 and VIQuatD zero-init shapes were not reachable.

## Fake matches taken out (2026-12-17)

- **Skill `initRamps` store order:** the 13:30 run "matched" 35 `Skill*::initRamps` by writing the fields through a
  volatile struct over `this` (rampview.h) and reading the floats as `extern const float D_...`. Both are fake-match
  constructs. The plain drafts are back in `#ifdef NONMATCHING` and the commits (e5975c98 and its neighbours) show what
  was tried. What is open: retail loads the float literals first and stores in an order that GCC's scheduler reorders
  from plain stores. A near miss for the permuter, not a reason for volatile.
- `Vehicle::startGuessForce` (stubs13.cpp) had matched only with volatile zero stores. The plain code is a chain, `f->z = f->y = f->x = 0.0f`,
  for each of the two points: before calling a store order impossible, try the chains in all six orders.
- `tools/fakematch.py --new-since <rev>` lists the constructs gained since a commit; the agent's push is refused while
  `--new-since origin/main` reports anything. fakematch now also flags `__asm__("...")` labels and literal-pool float
  externs (about 430 older ones remain: `tools/lit_convert.py` converts them).
- The rest were solved on 2026-12-18, so `tools/fakematch.py` (no arguments) must stay clean. What each one really was:
  - *A volatile store order* (lgKbdSetRepeatRate): try every order of the plain stores first. Delay, period, enable
    matches without volatile: the scheduler moves the store whose value needs a 64-bit extension to the end.
  - *A `memset` alias to stop the inline expansion* (PoisonArrowProjectile::msg_draw): an initialised local array,
    `short ambient[4] = {0, 0, 0x80, 0};`. GCC clears it with a call to memset, then stores the non-zero elements; all
    the elements must be spelled out (with three, the fourth is stored separately).
  - *A function that only matches with an unused declaration in a header*: move the function out (hudassignspell.cpp,
    firebombletdraw.cpp, objectgrid.cpp).
  - *Aliases of one global with different types* (GLibData): casts of the one `extern char GLibData[]`.
- Out of reach of the shared headers now, each in a file of its own with stand-in declarations: hudAssignSpellBookSpell
  (hudassignspell.cpp), playerNewQuickSpellToggle (playerquickspell.cpp), Player::msg_hurt (playerhurt.cpp) and
  Cyclops::Cyclops (cyclopsctor.cpp). A note that keeps a declaration out of a header because of one of these is out of
  date: declare it, list the function and build. MummyKing::setState, FireBomb::FireBomb, StaticFire::addSmokelet and
  ShockProjectile::buildShockChainList had matched for days and only waited for that.
- So when a finished function is blocked by a victim, move the victim: it usually matches at the first try (all four did),
  and it frees every other function it was blocking. Known ones left: playerGetPotionsLeft (player.cpp, has a static
  table), playerEvadeHandler (player.cpp).

## More matching notes (run of 2026-12-18)

- **Header fragility:** adding any new member declaration (ctor or method) to a class in src/main/gameobject.h changed Cyclops::Cyclops and Player::msg_hurt, whatever the line count or position. Guard the declaration and its definition with `#ifdef NONMATCHING` when ninja reports that mismatch (monsters.h edits were fine).
- **2^-16 literal:** spell it `0.0000152587890625f`, and the random float as `(float)(int)eRand() * 0.0000152587890625f`.
- **match.py columns:** the left column is retail, the right is ours.
- **inline helpers:** an `inline` helper is not emitted as in retail; open-code it.
- **item::description loop:** the ctor loop over the attributes loads 3 then -1 in retail and the `li` order differs in ours (FemaleDarkElf, MaleDarkElf, Mummy constructors).
- **Key function:** defining the first non-inline virtual function or an explicit destructor moves `_$_X` and `__tfX` to that file; update decompiled.txt.
- **Resource index:** `resources[k]` with k = (offset - 4) / 8 (`resourceMap {int id; AnimData *anim;}`); keep one `int k` for shared address computations.
- **Amb4 copy:** an 8-byte sdata array copied with lui/addiu and ldl/ldr is `struct Amb4 { short s[4]; }; extern Amb4 D_X[]; Amb4 amb = D_X[0];`, with `Matrix34 mat` declared before `amb`.
- **Male elf map:** the resource map of MaleDarkElf is `mDarkElfResourceMap`; assign chunkSet (the eRand call) before the f3C4 store.
- **gp floats:** a float whose low 16 bits are not zero loads from the gp (lit4 label); read its value in asm/data/main/lit4.lit4.s and write it as a literal (25000.0f), not an extern.
- **Point3 by pointer:** a struct copy whose later reads go through a base register (`addiu v0,sp,16`) matched with `Point3 *pw = &w; *pw = v;` and reads through `pw`; declare the locals in reverse stack order.
- **Signed char fields:** `lb` instead of `lbu` in retail means the field is `char`, not `unsigned char`.
- **Member models for destructors:** a destructor that calls listDestroy and lightRemove matches once the ListHead and Light members are modelled at their offsets (`~ShockProjectile() {}`).
- **gp float rounding:** if match.py reports a one-bit lit4 difference, change the decimal spelling (1.477971911f gave 3fbd2e2e, 1.4779720f gave 3fbd2e2f).
- **Reserved word:** `far` is a keyword in this GCC; do not use it as a variable name.

## Skill ramp tables (2026-12-21..23)

- Spell's fields from 0x0E to 0x5C are two sets of five ramps, stored as columns: `rampLevel`, `rampBase`, `rampRate`, then
  `rampLevel2`, `rampBase2`, `rampRate2` (skill.h; the old `fXX` names stay in a union). GCC keeps array stores in source
  order where it reorders named-field stores, which is what retail's initRamps show.
- All 59 initRamps match written as: the first set ramp by ramp (level, base, rate), then the second set the same way. No
  trick is needed; the literals need retail's exact spelling (tools/lit_convert.py).
- Lesson: 40 matched with the six columns taken as one table, and the last 19 resisted every order of it (thousands of
  tries). They were exactly the ones that use the last three columns, and those repeat the types of the first three. When a
  family half matches, compare what the failures have in common before searching further.

## Write counting loops upward (2026-12-23)

- GCC 2.96 turns `for (i = 0; i < 4; i++)` round when the body allows it, so a loop that counts down in retail
  (`li v1,3 ... bgez`) was usually an upward loop in the source. Copying the direction from the assembly
  (`for (i = 3; i >= 0; i--)`) gives almost the same code: the counter and the loop's constant load in the other order, or
  two registers swap. Near misses with "the -1 and the 3 are loaded in the other order" were this.
- item::description's constructor was written downward. Written upward it completed the FemaleDarkElf, Froglock, Skelight
  and WeaponRack constructors, SpellBlindingLight::run and SpellHateEffect::run, and broke nothing; every other form that
  fixed them broke item::createNamedList. gameClear matched the same way.
- To choose between forms of an inline function, score each on the drafts it should fix and on the functions that already
  match: the right one satisfies both.

## Engine accessors, containers and object natives (2026-12-23)

- **VI*/srs code links:** units at 0x01000000 and above build and check like the others; explicit template member
  instantiations link too.
- **objectFindObject (3 arguments) returns void** to its callers; declaring `int` loads the first list test into `v1`.
- **Object-list loops:** `for (int i = 0; found[i]; i++)` using `found[i]` directly, with `char name[0xA0]; int *addr;
  GameObject *found[N];` declared in that order, gives retail's stack layout. Deleting loops are `while (found[i])`.
- **Store order in small setters and constructors:** the store in the `jr` delay slot need not be the last statement;
  try rotating the statements (usually the last retail store comes first in the source).
- **Globals outside small data** (engine and SSL code): `extern T D_x[];` avoids `$gp` addressing, but such a symbol
  only links if something defines it. A label that only the removed asm referred to is left undefined at link.
- **Container templates** (src/engine/vicontainers.h): define members out of the class so `Begin` calls `End`
  instead of inlining it, and instantiate per unit with `template int VIPool<X>::Size() const;`.
- **Inline destructor emitted out of line:** `#pragma interface` in the header, `#pragma implementation "x.h"` in the
  unit that owns it, and `~T() {}` in the class.
## Lights: call lightSet (2026-12-23)
## Constructors: members build themselves, in declaration order (2026-12-23)

- Retail's constructors start with the members' own constructors, inlined, in the order the members are declared (after the
  base's, before the body). Hand-written copies of that code in the body, in whatever order a permuter liked, were behind
  "the scheduling of the prologue", "stack slots" and "store order" notes in dozens of drafts. Known member constructors:
  - `ListHead() { first = 0; }` (list.h). Never write `x.first = 0;` at the top of a constructor.
  - `Light() { mode = 0; castsFloorLight = 0; }` and `Light(at, r, g, b, a, radius, sortKey)` (lightset.h, 49 uses): write
    `: GameObject(pos, 0, 0), light(pos, 200, 150, 50, 0, 240.0f, 1.0f)`. The falloff is 1 / radius^2, computed after both
    radii are stored (it matters when the radius is 0). The radius and colours can be read from retail's constants; a
    radius that disagrees with the falloff is a mistake. `lightSet(l, ...)` is the same for a light that exists already.
  - Point3 members: `steer(0.0f, 0.0f, 0.0f), home(p)` (Creature).
- The same holds at the other end: a local `ListHead found;` empties itself, so an explicit `listDestroy(&found);` before the
  return is one call too many (SpellConvertUndead).
- An array member of objects with an empty constructor leaves an empty counting loop (`li v0,63 ... bne`) after the base's
  constructor: UndeadKnightClone has `Point3 f3C0[64], f6C0[64];`.
- `Point3 at;` right after a Light in a class is the light's own position counted twice, and shifts every later field by 12
  (ShockOfFrost, the arrow projectiles, FireFly): a Light is 0x3C bytes, position included.
- **The literal pool gives the source order of the float constants.** Retail's .lit4 entries of a function lie in the order the
  source uses them (1.0f, 2.0f and the like are built with lui and are not in it): reading them put UndeadKnight's
  assignments right, 165 to 189 of 190 at once.
- `Spell(int rank, Creature *caster, Skill *skill)`: list04 clears itself, then rank, caster, skill, rand, in that order, in
  every spell. The nine versions we had were each tuned to one file.
- A store that retail makes twice is real (SpellDiseaseTrail sets caster, rank and skill again; Generator clears its list
  again): the member's or base's constructor, then the body.
- Constructors still far off that hold a light: FireFly, FireStorm, IceBall, JumpGate, HolyBolt, SpellBlessed,
  DarknessProjectile, UndeadKnightClone, LostSoul, AddParticle (default-built light, filled in later without the
  castsFloorLight store).
- A light recoloured afterwards is a chain, `light.colR = light.worldCol[0] = 0;` (MissileWeapon).
- `tools/stmt_moves.py <file> <function>` tries independent statements in other places, for a draft whose only difference is
  the order of a few stores (it finished LightEffect and Vampire). It is slow: give it `-t 600` in the background.
- **Inline message writers:** `lw` of a value then `sb` into a message means an inline helper with `int` parameters
  (invShutDown).
- **`switch` for two cases:** retail's `beql; beql; b default` with a shared tail is a `switch`, not if/else-if
  (VILList::PriorityInsert).
- **Cross product signs:** `-x * v.z + z * v.x` gives `neg.s` + `add.s` (VIVect3::operator^).
- **Inline clamp helper:** `atLeast(v, lo)` makes retail compare against a register holding the constant (`li; slt`)
  where a literal gives `slti` (drawDialog, advanceFrame).
- **Local bool before `||`:** `int reached = f(); if (reached || cond)` gives a shared-tail layout that the direct `||`
  does not (GnomeNavigator::msg_run).
- **Expression in the argument:** writing `(short)a * (signed char)b` directly in the call keeps the early loads
  (DoorSwing::msg_run).
- **Inline setters:** a `setColor`/`setPoint` helper with value parameters evaluates the values before the stores, which
  changes store order and tail merging (AntQueen::findEvadeDestination, drawCharacterCallBack).
- **Struct view for a split offset:** retail adding part of a field offset to the table base and the rest in the load
  means the pointer is read as a member of a sub-record at that offset (updatePS).
- **Literal order:** float literals are pooled in statement order; if retail stores two of them into each other's fields,
  check the pool values and reorder the statements rather than the values (AntQueen::AntQueen).
- **Camera-follow test:** `gameCam->f34 == 1` showing up as `xori v0,v0,1; bnez` comes from a file-local
  `static inline bool cameraFollows()` returning the comparison; adding it as a Camera method in net.h changes
  playerEvadeHandler, so keep it in the .cpp (mcHeartBeatRun, the Gnome and Rondo msg_draw).
- **Search then append:** a string-table search that ends in `return` inside the loop, with the store repeated after
  it, lets GCC cross-jump the two tails; a `goto found` does not match (scriptSetGameState).
- **Old drafts can be wrong:** check a draft's constants and branch conditions against retail before tuning its
  code shape (mcHeartBeatRun had 393 for 402.0f and a wrong condition).
- **Retry "permuter only" ctors by hand:** try every order of the plain member stores; SkillHarmTouch's matched with
  no dummy local.

## Shapes that finish near misses, and the tools that find them (2026-12-23, evening)

Try the tools before spending time on a draft that is a few instructions off. Each prints the body when retail's code comes out;
read it, then write it cleanly. Give the full signature when a name is overloaded.

- `tools/rewrites.py [-t secs] <file> '<Class::func(args)>'` tries the rewrites listed below, keeps what comes closer, repeats.
- `tools/order_search.py [-j N] [-t secs] [--shuffle] <file> '<Class::func('` moves statements about (constructors, setters).
- `tools/chainsearch.py [-j N] [-t secs] <file> '<Class::func(args)>'` rebuilds blocks of constant stores as chained assignments.

They compile through the real compiler flags and compare instructions **and** addresses (globals, tables, callees), not the
values of float literals: `tools/match.py` has the last word ("code identical, but N word(s) of its data differ" = a literal).

What retail's source turned out to look like, most frequent first:

- **Chained assignments.** Several stores of one constant are `a = b = c = 0;`. The last name is stored first, and the chain
  gives one register that lives through all of it: `f30 = fFC.x = fFC.y = 0.0f` (Prop::Prop), ten variables in startPacket,
  `noAdvanceTime = sentStatePacketFrameNm = msgBufferSent = 0` (netInit).
- **No needless temporaries.** `float mk = k * mass; float yy = sy * sy;` before use costs registers and order; write the
  expression where it is used and let the compiler share it (bodyInit: 71 -> 128 of 128).
- **Points by constructor or operator.** `Point3 p(x, y, z)`, `pos + Point3(0.0f, 0.0f, 84.0f)`, `q += p`, with `vec.h`; not
  field by field, not through a pointer to the local (sign in retail: x stored through a pointer register, y and z through sp).
  A point passed to a function can be built in the argument.
- **`if (!x || y <= 0) continue;`** at the end of a loop body, where a draft has `if (x && y > 0) { ... }`: the float compare
  comes out as c.le.s / bc1tl instead of c.lt.s / bc1fl (cutStop).
- **Counting into the member**: `f22C = -1; for (bits = fE8; bits; bits >>= 1) f22C++;`. The compiler keeps the member in a
  register during the loop and stores it after; drafts with a local, an `if` and a do/while don't match (PhProp::PhProp).
- **`x[n] = new (blockAlloc(sizeof(T))) T(...)`** in one statement, not alloc, test, construct, store (Vehicle::addWheel).
- **An int local, then a byte store**: `int who = inventory[i].f38; msg[1] = who;` loads the word (lw, sb); `msg[1] =
  inventory[i].f38` loads the byte (lbu).
- `if (...) a = f(); else a = 0;` stores in both branches, `?:` once at the end (StaticFire).
- `strcpy(dst, "literal")` is expanded in line (ldl/ldr/lb): use the literal, not a D_ symbol.
- A small array declared with its size (`extern short playerStartYaw[4]`, up to 8 bytes) is gp-relative; without it, lui.
- A `short` local for a value that retail sign-extends once (item::setupHalo).
- An array index into a member behind a cast pointer: `((Body *)(list[i].b + 8))->def` keeps `list + 8` as the loop's base and
  0x10 as the displacement; every form that names the whole offset folds into the symbol (updatePS).

**The order of stores.** Before register allocation the scheduler puts the stores that end a register's life ahead of the
others. Stores of $0, and of constants that are used again later, form a late group that keeps its own order. So the order in
retail is not the source order, but within each group it is.

**A member whose class has a base** destroys that base with 0 as the second argument (AnimationState4 is an AnimationState), so
`0` there doesn't mean that the outer class inherits from it. The class's `__tf` function tells: `__rtti_si` is one base,
`__rtti_class` several (Catapult has one).

**Two globals of one kind: declare them in address order.** playerGetPotionsLeft changed when a class in creature.h gained a
declaration (CSE's hash follows the memory layout: `tools/fragile.py`). With `healthPotionsLeft` declared before
`manaPotionsLeft`, as they lie in memory, it comes out right in every layout. Try this first when an edit in a header breaks
a function that indexes two neighbouring arrays.

**One test for each reason to leave**: `if (a < b) return 0; if (c < d) return 0; return 1;` gives bc1fl with `move v0,zero`
in the slot; `if (a < b || c < d) return 0;` and `return x && y` don't (VIBRect::Intersect, VIBBox::Intersect).

**Index, don't point.** `a->slots[i].flags` written out each time, not `s = &a->slots[i]; s->flags`
(animRemoveNonpermanentAnimations: 16 -> 58 of 58).

**Constants go straight into the calls**, not into locals first, even when three calls repeat them; a global that is passed
three times (`worldScrz`) is the exception, it was copied to a local (worldSetViewMatricies).

## More shapes, from the monster, skill and spell families (2026-12-24)

`tools/rewrites.py` and the searches now also compare where branches go, and score functions with jump tables. A near miss
whose only difference is "a likely branch instead of a plain one" often had a **wrong condition**: retail jumps somewhere else
(Skeleton::dropItem's test is `(a && (which == 6 || !b)) || (c && d)`). `misdirected()` lists such branches.

- **The attribute loop is a helper**: `setAttribute(d, type, value, v1, v2)` of `attribute.h`, where a draft has the search over
  four attributes written out (monsters' initType / initWeapon / initAttackVariant, projectiles' msg_collision). Its spread is
  `base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f))` with `float range = (float)base * 0.2f;`, all in the call.
- **One `int base;`** shared by the cases of a switch, not one for each.
- **Text order of cases = order of the blocks in retail**; read the jump table for the numbers, including cases that do nothing.
- **A value that is returned as int stays an int**: `int speed = s->getRankValue(1, rank);`, converted at each use, not a `float`
  local (SkillFrostStorm::cast, SkillPoisonRain::cast).
- **Reuse the parameter**: `rank = getRank(rank, 20);`, not a new local.
- **A list is declared right before its use**, and its destructor empties it: no `listDestroy(&found)` written out. Some casts have
  an unused `ListHead` declared before the used one: it has a constructor, so it is not a frame trick.
- **Spell constructors set `rank`, `caster` and `skill` again** after `Spell(r, c, s)` has: retail has the stores twice.
- **`new (blockAlloc(sizeof(T))) T(...)`** is the placement form with the double null test; `::new (blockAlloc(0xBC)) LightEffect(...)`
  when the class has an operator new of its own.
- **Random floats through an inline member** (`float randFloat() { return (float)(int)eRand() * 0.0000152587890625f; }`): the other
  operands are then evaluated before the call (SpellBlessed's constructor).
- `x += 8; if (x >= 0x80) ...` on the global itself, without a local copy (jumpGateTaskRun).
- `GameObject *owner = 0; if (f4C.first) owner = ...;`, `bool byPlayer = false; if (a && b) byPlayer = true;` in the collision
  handlers, where `?:` gives other registers.
- A block of padding in a boss class can be an `item::description attack` with a constructor (VampireLord, MummyKing, LavaMonster).
- Odd literals are real where the data says so: 0.649999f, 0.600001f, 22.499685f. The instructions can be exact and the literal
  wrong: only `tools/match.py` compares it.
- **A virtual that is declared only for drafts changes which function is called** in the build: LavaMonster's constructor calls its
  own getModel. `match.py` defines NONMATCHING, the build does not: take the declaration out of its guard with the function.

## Shapes from the particle and projectile family (2026-12-24, second batch)

- **Random point in a sphere** is an inline helper: `inSphere(this, &v)` or, by value, `randomPoint(this)` (insphere.h). Scaling is
  another one: `vel = times(randomPoint(this), 13.0f)` with `times(const Point3 &, float)`; as an initialiser or as an
  assignment are different code.
- Write whole-vector operators (`v *= k; p += pos;`, vec.h) rather than one line per field.
- Declaration order decides stack slots (first declared is lowest); loops sharing the same vectors had them declared once above.
- Count loops up (`i < 1` too); the compiler reverses them itself. `if (r > 0.0f) continue; x = a;` and `if (!(r > 0.0f)) x = a;`
  differ in the branch.
- A named constant (`float speed = 57.6f;`) before a loop puts its load ahead of the counter.
- The type of a counter field shows (`li 0xffff` or `addiu -1`, lhu or lw). `(int)(eRand() % 32767) - 0x4000` gives `addiu -16384`.
- `scale * scale * k / 120.0f` keeps both constants, in that order. "Code identical" can still have wrong constants: run match.py.
- A constructor both standalone and inlined elsewhere: standalone copy in a `...ctor.cpp`, `inline` one in the user's file.
- A by-value parameter copied to sp+16 (not sp+0) means some call in the function passes arguments on the stack.
  SpellUndeadShield::run has this and 96 unused bytes, probably from code compiled out.
- **Implicit copy constructors show the class layout.** Each member is copied in turn, so a `char pad[N]` standing for
  alignment is copied byte by byte (remove it), two block copies with different scratch registers are two members, and
  the order of word copies depends on the members' types (`bool`, 4 bytes, differs from `int`).
- **A header shadowed for an experiment is not used if another header includes the real one** (quote includes search the
  including file's directory first): copy the whole include chain, and check with an `#error`. Parallel match.py runs of one
  file name need separate FAYDARK_MATCH_OUT directories.
- A clone() that differs only in the order of the last few member loads: try one of the class's `int` members as `bool`
  (FireBeetle, Gnome, Ant). Before keeping it, check that no code stores anything but 0 or 1 in that member.
- **Named `Point3` locals passed by value** (`Point3 lo(...), hi(...); f(lo, hi);`) can give retail's frame without extra
  copies, where temporaries or operator results as arguments add stack slots (StaticFire's float constructor).
- **Particle sprays: a random-point member returning `Point3` by value** (in-class, `do`/`while` rejection) with
  vec.h's operators (`vel = inSphere() * 15.0f; at = pos + inSphere() * radius * 0.25f;`) reproduces retail's stack
  temporaries. Declare `Point3 vel; Point3 at;` where retail's slots are: outside the loops if two loops reuse them.
- **The PS2 compiler truncates float literals.** When match.py says only the data differs, write a literal slightly
  above the exact value (`13.276893f`, `0.507995f`).
- **A particle's function-local `static ParticleDef x(...)` links to retail's `name.NNNN`.** Retail's is 0x50 bytes;
  particle.h's is padded to 0x98, so the file declares its own struct.
- **Declarator order in one declaration** changes register and scheduling choices: `float x2 = .., y2 = .., w2 = .., z2 = ..;`
  matched where `z2, w2` did not. On a same-size near miss, try swapping declarators and nearby independent stores.
- **A member's type changes the scheduler's order** (GCC's alias sets follow pointee types, and `bool` differs from
  `int`). On a near miss with loads or stores swapped, try the real types: Container's `_modelHeader *`/`_texture *`
  instead of `void *`, SnowballSpell's `bool f6C`.
- **`eRand()` returns unsigned**: where retail has `bgez` on it, write `(int)eRand() < 0`, or the branch is optimised away.
- **Arguments retail never sets are leftovers being passed on**: if a call lacks `move a3,zero; move t0,zero` while the
  registers still hold two earlier values, the source passed those values (Sparks::msg_collision's attack call).

## File order, element or pointer, and two-instruction ifs (2026-12-24, third batch)

- **Define functions in retail's order (their addresses).** A function that calls one defined above it in the file gets other
  delay slots: `bnezl`/`beql` where retail has `bnez`/`beq`. When that is all that differs, move the caller above its callee,
  with what it needs declared. This finished Orc::setState, VampireLord::setState, Goblin's and WoodElfSoldier's constructors
  and HUDDrawFrame.
- **Compile a draft without the functions above it before rewriting it.** If the result changes, the file order is part of the problem, and
  any search over the draft's code works on the wrong baseline. MGWorldmap::test was exact all along, at 506/515 in its old place.
- **An array element, or a pointer to it: retail chooses use by use.** `Trail *t = &trails[slot]` and `trails[slot].id` are
  different code. Test the id on the element, then set the pointer inside the `if`; read one field through the array
  (`inventory[screen].f34`) while the rest goes through the pointer. Took P_SplineTrail from 327/363 to a match.
- **`xori v,x,0` before a `movn`/`movz`** is an `if (c) x = e;` whose `e` takes two or more instructions at first and one in the
  end: `found = &list->items[i]` (msgShopBuy), a sign-extended global (hudRunNoControllers). A plain copy gives the bare movn.
- Hand-written `if (a[1]) { do { ... } while (a[i]); }` was `for (int i = 1; a[i].id; i++)` on the array itself.
- A vector helper that writes its result through a pointer from a local (`Point3 r; ...; *out = r;`) copies once; returning
  the local copies twice, and returning `Point3(...)` stores in another order (cross in particledef.cpp).
- `x = f(); y = field;` or the other way round shows in the delay slot of the call.
- The compiler's output can depend on the length of the source path (docs of tools/fragile.py): test copies of a file under a
  path as long as `src/main`, with the file's own name.
- A header edit can flip a matched function whose code depends on the text before a name (Skeleton::setState: 7 layouts of 9 match).
  Score every spot for that name's declaration and take one that matches in all of them, usually right after the header it needs.
- **`a = a + pos` and `a += pos` differ.** The first builds a temporary Point3 and copies it, as retail often does (FireStorm::msg_run
  gained 60 instructions); likewise `x = Point3(f())` for an extra copy of a returned point.
- **`xori` in a chain of tests** can come from `if ... else if` where the source was written as two `if`s (AntQueen::setState).
- **A loop condition wrapped in an inline function** stops gcc copying the exit test to the loop entry (monsterSpawn).

## Reading a class's layout off its clone() (2026-12-24, fourth batch)

- **clone() is the class declaration in disguise**: the implicit copy constructor loads and stores every member, and only the
  members. lbu/sb is a char, lhu a short, lwc1 a float, `ldl/ldr` + `lw` (12 bytes) a Point3, 36 bytes a Matrix33, 64 bytes
  an fxWeaponState, an `ld/sd` loop over 0x48 bytes an item::description, a call a ListHead. An offset that is never copied is
  padding, not a member (LavaMonster 0x3CC, BlackWidow 0x40C). A `char pad[...]` member copies with a byte loop.
- **Then the order of the lw/sw tells int, bool and pointer types apart**: a load never passes a store of its own type. Where
  retail loads one field before it stores its neighbour, the two have different types. Confirm with the code: the flag is the
  one that only ever holds 0 or 1 (Goblin, Orc and Skeleton: "has a helmet"), the pointer the one that is passed as one.
- Casts at the uses (`(_modelHeader *)f104`, `(Matrix33 *)&f100`) are the types: declare the member that way first.
- This matched 21 clones at once (Orc, Goblin, Skeleton, VampireLord, SpiderQueen, NPC, MissileWeapon...).
- After a header edit, a matched function may come out different because of the text before it. `tools/settle.py FILE MANGLED`
  lists the places for a declaration or an #include where it matches in every layout.

## Shapes from the spells' run functions

What twenty spell functions needed, all of it visible in retail's instructions:

- **Give the shared class its real members.** `Spell` has `signed char rank` at 0x00 and `Skill *skill` at 0x08. Reading them through
  a cast or an accessor makes the load alias everything; through the member it may move past the store to `syncRandState`.
- **A field that is an enum in retail must be an enum.** Its stores do not alias the ints around it, so they are scheduled
  differently. The player's state (0x578) is one: with `PlayerState` the constructors of `SpellBash`, `SpellShieldBash` and
  `SpellCyclone` match, with `int` one store is out of place. The same goes for `resources->lump` (a struct member) against `char **`.
- **A loop bound that is copied right before the loop** (`sw s2,288(sp)` or `move s8,v0` after the entry test) is an expression in the
  loop condition that reduces to something already computed: `i < r * perRank + 58` with `perRank` 1, `i < count + base`. A plain
  `i < count` leaves only one register.
- **`(int)((unsigned short)syncRand() % 100) + 1`**: the 16-bit cast adds an instruction that disappears later, but it is there when
  the loop pass counts the loop, and it decides whether one more constant is moved out of the loop.
- **A constant moved out of a loop in ours and not in retail** (or the other way round) is that same count. Look for a cast, a
  temporary or an inline that folds away; do not reorder the statements.
- **Two float constants multiplied together** (`a * 0.0166f * (n * 0.01f)`) are folded into one. When retail loads both, one of them
  is computed in an inline (`percent(n)`) or a variable.
- **`vel = times(randomPoint(this), 0.0f)`** explains a random point that is computed and then replaced by a zero vector.
- **Glow colours**: `glow.r = glow.r2 = x` stores r2 first, `glow.r2 = glow.r = x` stores r first. Colour by colour in the order r, g, b, a
  covers every function so far; four directions times 24 orders can be tried in one go.
- **`return h ? (int)new (...) X(...) : 0`** and `if (h) return (int)new (...) X(...); return 0;` differ in the first stores of the
  inlined constructor. Retail's `SkillHammerOfWrath::cast` is the second.

## Stack space of code that is not there

A block under a condition that is always false still reserves its stack slots, and the argument area of its calls, in this compiler; the
code itself disappears. Ten area effects (the lightning, fire and cold weapon spells, `SpellUndeadShield::run`,
`SpellDiseaseShield::run`, `SpellWizardBeam::run`, and the `msg_run` of `FireStorm`, `FireFlare`, `PoisonRain` and
`DiseaseTrail`) have 16 bytes of outgoing arguments although no call in them passes any on the stack, and most have 128 unused bytes
right before the list of the objects they found. Four `P_Line` calls (ten arguments, two points each) under a false condition give exactly that
in `SpellLightningWeapons::run`, `SpellColdWeapons::run`, `SpellFireWeapons::run`, `SpellUndeadShield::run`, `SpellDiseaseShield::run`, `PoisonRain::msg_run`, `FireStorm::msg_run`, `FireFlare::msg_run` and `DiseaseTrail::msg_run` (two squares, 256 bytes), which then match. That the block draws a square is an inference from the sizes, not something
retail shows. The project owner accepted it for those nine functions, one by one (tools/fakematch_exceptions.txt). `tools/fakematch.py` refuses such a
block anywhere else. The 16 bytes alone prove nothing: `FireBombletJr::msg_run` has them too and matches in plain code; the unused bytes before the
list are the evidence. Each of the others needs its own evidence and its own agreement, and stays a draft until then.

## Reading the order of assignments off retail

A constructor or an init function that is the right size and differs only in the order of its stores can be solved by hand:

- The compiler moves **the last use of a shared constant ahead of its other uses**; everything else keeps the order of the source. So
  in retail a store that comes too early uses a constant whose other stores follow later, and it is the last of them in the source.
  With that undone, the source is usually the plain ascending order of the fields (`LavaTractor::set`, `Boat::set`, `Camera::Reset`).
- **All fields from one point on 4 bytes off** is a missing or an extra member (`HammerOfWrath`, `LavaTractor`): compare the numbers
  before looking at the order.
- `min.s`/`max.s` operands: `b < a ? b : a` gives `min.s x,a,b`. The constant of `min(1.0f, x)` always comes out second.
- **Some of retail's `min.s` come from inline assembly, others from `?:`.** Signs of the assembly: a minimum of two known constants that is still
  there (Camera::DisableZooming), the constant as the first operand, loads that stay behind it, never in a delay slot. Of retail's 355
  `min.s`/`max.s`, 21 sit in a delay slot: those are `?:`. The helper needs the owner's agreement for each function
  (tools/fakematch_exceptions.txt): leave such a draft in `#ifdef NONMATCHING` with a note.
- A chain `a = b = c = x` stores c first.
- gameInit's stores were in the draft in a different order because the names had been matched by value; `match.py` checks the
  symbols, `filevar`-style comparisons that mask them do not.
- The same goes for float constants: only `match.py` compares them, so a function is matched when it prints OK, not before. The compiler
  cuts decimals off instead of rounding: write the shortest decimal that is not below retail's value (0.0166666667 comes out one step low
  as 0.016666666, 0.592001 is right where 0.592000961 is not).

## The end of a loop that is not there

The first pass of common subexpression elimination stops at the end of a loop: what it knows about registers and memory is forgotten there,
even when the loop leaves no branch, as `do { } while (0)` does. The trace is a value that is reloaded right after it was stored, and the
address of a local taken a second time, in straight code. `SpellDiseaseShield::run` has it. The cause is a macro in the original, which plain
source cannot show, so it needs an exception (tools/fakematch_exceptions.txt, kind `while (0)`) and the project owner's agreement each time.
Look first for a real loop that ends there, such as a random point drawn until it is inside the sphere.

Two constants that retail multiplies separately (`r * density * (r * 3.14159f)`) are merged by the compiler unless one half is computed in an
inline of its own (`area(r)`).

- **A constructor call before the inline member stores** means the data is a real member whose class has that constructor, not loose fields or
  a helper that fills them.
- **A switch that tests `== 1`, then `< 2`, then `== 0`** has one more case than its bodies suggest: an empty `case 2: break;` gives that order.

- **A search loop whose bottom test is merged with the one at the top** (`beqzl` back to the first test) only comes out when nothing is hoisted
  in front of the loop, and the loop pass hoists a constant only if the loop is short enough: in `FireFlare::msg_run` 122 instructions in the
  pass's second run was just under the limit. Passing the higher damage straight to `setAttribute` instead of naming it first made the loop
  long enough, the `-1` of the weapon's constructor stayed inside, and all 894 instructions fell into place. `-dL` prints the lengths
  ("Loop from ... real insns") and each decision ("moved to", "not desirable").

- **Check where the branches go before anything else.** `DiseaseTrail::msg_run` looked like two swapped neighbours and a `beqz` for a `beqzl`;
  in truth one branch went to the wrong place: without an owner, retail skips `isEnemy` and attacks. The comparison said so ("goes elsewhere",
  `!=` on a branch in match.py), and some 90 rewrites were tried without reading it.

- **Which way round an early return is written** shows in the branch: `if (r < 0) break; return;` gives `bgez` to the exit and a jump to the
  check, `if (r >= 0) return; break;` gives `bltz` to the check (`serviceResult`).
- **One counter for the whole function**, as in Sony's C samples (`int i;` on top, used by the loops and by `i = 10000; while (i--);`), gives
  another register than a counter of the inner block.
- **`Point3` operators as members** (`a - b`, `a + b`, `a * s` inside the class) address array elements differently from the free ones of vec.h:
  the arms of `SpellWizardBeam::run` need them, `OniBall::msg_run` needs the free ones.

- **"Only register numbering is left" is not a verdict.** `objectFindInBox` had 70 of 137 instructions the same: independent statements (four
  clamps) in another order renumber everything after them. With few statements, try all orders before giving up.

## SDK library code (ee-gcc2.9, C)
- **A `do { } while (0)` macro is not free** in ee-gcc2.9: a `return` or a copy loop inside one compiles differently from the same
  statements written out. Write the statements out.
- **RPC request headers** (libfs): the order of the three stores (result buffer, size, semaphore id) and whether the id goes through
  `sd->h.sid` or `_send_data[0]` differ from function to function; try the orders.
- **The buffer given to the call** may be `sd` or `_send_data` again; retail shows which by the register it passes.
- **A final call to a void function** becomes a bare `j`; if retail has `jal` and a frame, the function returns that call's value.
- **The declared return type of a callee** changes the register used after the call (`v0` or `v1`), even if the value is not used.
- **No stdarg.h** for src/lib/sce: define va_list, va_start and va_arg in the file (see sceFsIobSemaMK.c).
- **Hand strength-reduced loops** in a draft (walking pointers, counting down) usually match once rewritten as plain indexed
  loops that index the global or member directly, with no cached pointer.
- **`if (r < 0) return r; return 0;`** gives the `movn` form of an error pass-through.
- **A small `static inline` lookup with early returns** can reproduce retail's separate result path per branch; taking an
  `unsigned short` result into an `int` changes `bnezl` to `bgtzl` on a `<= 0` test.
- **Order of consecutive struct stores** is worth permuting exhaustively when only registers differ (soundAddSound).
- **GNU89 `__inline__` without `static`** emits the function at the end of the file and still inlines it into its callers.
- **A libgcc helper declared and called by name** (`__divdi3`, `__muldi3`) is an ordinary call, so memory is read again
  after it; the `/` and `*` operators let GCC keep the loaded value across the call (Reflection_coefficients).
- **Folding a temporary into its expression** (`P[m] = P[m + 1] + ((K[m] * *r) >> 15)`) can move every register of a
  loop when one `temp` variable is also used elsewhere in the function.
- **The type of an out-pointer** (`int *` rather than `void **`) decides whether its store may move above earlier `int`
  stores (type-based aliasing).
- **A callee's declared return type** changes register choice in the caller even when the result is unused (a reload
  lands in `v1` instead of `v0`, or two instructions swap). When a draft is off by a register or one instruction pair,
  compare each extern declaration with the callee's real definition.
- **Divide by a round float.** `x / 100.0f` compiles to a multiply like `x * 0.01f`, but is scheduled differently
  (amxDecayPlayerLights matched only with the division).
- **Explicit template instantiation per unit** (`template int VIPool<X *>::Clear();`) matches many container functions
  at once. match.py reports a `jal` difference in a caller until the called member is instantiated too.
- **Inline accessors in a loop** (`for (i = Begin(); i != End(); i = Next(i))`) give retail's reloaded end constant in
  VIArray<T>::DestroyPool, where a hand-expanded loop does not.
- **One inline template helper for a family of sized accessors** matched all ten buffer_read_<type> functions.
- **Placement new declared `throw()`** (`inline void *operator new(unsigned int, void *p) throw()`) gives retail's null
  check before each element constructor.
- **Container storage is raw chars:** VIArray allocates `new char[n * sizeof(T)]`, constructs with one placement new per
  element and frees with `delete[] (char *)data`; `delete[] data` adds a second destructor loop.
- **DestroyPool advances the index before destroying** (`int j = i; i = Next(i); data[j].~T();`).
- **Per-unit inlining differences** of the same template are reproduced with a macro defined before the include
  (VIPOOL_CALL_DESTROYPOOL, VIPOOL_INLINE_END, VIPOOL_INLINE_ITERATORS, VILIST_INLINE_END).
- **Sign extension after `andi`** (`andi; dsll32; dsra32` for a tested bit of an unsigned long) means the bit went
  through an int: `unsigned long bit = v & 1; int flag = bit;`. `int flag = v & 1;` folds the extension away.
- **A `-finline-functions` signature:** retail has small non-`inline` file-local or earlier functions expanded in their
  caller (initSif in main/vblankHandler).
- **Byte-swap append helper:** pass the value as `const T &` and read it as `(&from[(int)sizeof(T) - i])[-1]`; a by-value
  parameter or `from[sizeof(T) - i - 1]` comes out two instructions short.
- **Out-of-line copy and inlined callers of a header function:** `#pragma interface` in the header and
  `#pragma implementation "x.h"` in one .cpp emits the in-class inline there (viraster.h).
- **Constant stores in the wrong order:** for a run of independent stores the compiler often emits the last source
  statement first, then the others in order; write the retail first store last.
- **Static member addressed with `lui` although it is small:** declare it as an unsized array
  (`static int sBgmVersion[];`); the symbol name is unchanged and gp is not used.

## More matching notes (run 37, engine RealmService)
- **Null test after new**: retail tests the `new` result before calling the constructor, so declare
  `void* operator new(__SIZE_TYPE__) throw();` in the engine unit.
- **Order in the file**: a function that differs only in scheduling may match when moved elsewhere in its file, and
  adding declarations or definitions can break earlier matches. Re-check the whole file after either.
- **Key function**: `#pragma implementation "header.h"` in one unit emits a header class's vtable, type_info and
  destructor there.

## More matching notes (run 38, engine setters and small methods)
- **Tail call implies a value:** retail ends in `j X` only if the forwarder returns the callee's result; a `jal`
  forwarder is `void`. The callee's declared return type also affects register choice (`int Close();`, not `void`).
- **strdup setter:** `if (f) free(f); if (a) f = strdup(a); else f = 0;`; a ternary does not match.
- **`delete[]` then clear:** read the branch target to tell `if (p) delete[] p; p = 0;` from the braced form.
- **Vector Distance:** needs a named temporary (`d = *this - v`) to get retail's stack frame.
- **`t6VIPool1Z...` is `VIPool<T>`:** the 6 is the name length and the 1 the parameter count.

## More matching notes (engine accessors and wrappers)
- **Engine and `-G0`:** asm/srs has no `%gp_rel` access. A draft that differs only by `%gp_rel` versus `lui` is right;
  check it with `--cflag=-G0` and leave it unlisted while the engine is built with `-G8`.
- **Static member functions:** if the arguments sit one register lower than the mangled signature suggests (`a3` where
  `t0` is expected), there is no `this`; declare the function `static`.


## More matching notes (engine release and create functions)
- **Release by reference count:** `if (--r->refCount <= 0) { ...; if (pool.Erase(i) < 0) return -1; } return 0;`
  gives retail's two separate return paths; an early `return 0` does not. A local `VIPool<T> &pool = member;` puts the
  pool address in a saved register at entry.
- **Null check around a constructor:** retail's `beqz` after `__builtin_new` is
  `new (operator new(sizeof(T))) T` with the inline `throw()` placement form, not plain `new T`.
- **Constructor store order:** if two zero stores around a member constructor call are swapped, assign them in the
  constructor body in the other order.

## Engine classes (2026-12-26)

- **Place the vtable pointer with a layout base class.** GCC 2 puts it after the members of the class that introduces
  the first virtual, so members before it go in a plain base class and members after it in the derived class.
- **Inline member methods and accessors fix base registers.** `mGrid.Init(w, h)` forms the member's address in a saved
  register, and `Room(i)` or `Anim(i)` accessors change `addu` operand order.
- **Engine globals behave like `-G0`.** Declaring them as unsized arrays (`extern int g[];`, then `g[0]`) avoids
  gp-relative accesses; float and small string literals still go gp-relative under `-G8`.
- **A different result register can mean a returned value.** `li v1,1` in retail against `li v0,1` in ours: the
  function returns the callee's result.

## Engine constructors, destructors and shared headers (2026-12-26)

- **Stand-in classes are enough for constructors and destructors.** Declare the member and base types with the right
  sizes; a declared-only member destructor or constructor reproduces the call, an inline one reproduces the inlined body.
- **The virtual destructor's slot shows at `delete`.** When retail loads the call through vtable offset 8
  (`addiu v0,v0,8`), the destructor is the class's first virtual; declare it first.
- **Pairs of vectors zeroed in a constructor** can be a small box struct whose own constructor calls `Set(0, 0, 0)` on
  both members (VIZoneRoom, VIPrimBuffer).
- **Adding declarations to a shared header** can change the code of other units that include it. Rebuild after every
  header edit; if a unit breaks, move the declaration into the one file that needs it.

## Libraries and statement order (2026-12-26)

- **C library drafts that were compiled as C++** (Logitech lgAud, lgkbm) often match once the file is C under src/lib: check the
  language before steering the source.
- **`extern int *p[]` and `extern int p[]` alias differently in C**, which changes how loads and stores are scheduled.
- **Saved registers swapped between parameters** can come from the order of independent member stores: HolyStrike's constructor went
  from 119/126 to exact by trying the orders of four assignments.
- **`-finline-functions` units** (MPI): inline candidates are emitted at the end of the object; a whole file can match only with it.
- **`x && call()` returned from a function** may keep an extra saved register; `bool valid = x; if (valid) valid = call(); return valid;` matched retail (connection_is_valid).
- **Byte-swapping read loops**: `(&out[n - i])[-1] = data[i]` matched every read, where a decrementing `char *to` broke the ones that add a base afterwards.

## Engine queries (2026-12-27)

- **One `jal` with arguments set on two paths** comes from a call in each branch, each with its own result check.
- **BSP walks** want a node accessor on the tree (`VIBspNode &VIBspTree::Node(int) const`): it gives retail's `addiu sN,this,0x44`.
- **A midpoint in a ray walk** is written per component (`mid.x = (end.x - start.x) * t + start.x`), not with VIVect3 operators.
- **Dot-product register order** may need two statements: `float time = a - b; time *= k;`.
- **`result = F(..) != 0;` and `if (F(..)) result = 1;`** differ (`sltu` against `movn`).
- **Constructors the permuter farm can't set up** (`setup_failed`) are still worth an exhaustive search over the order of their member
  stores: VISoundSprite's constructor matched that way.
- **SGI's allocator** declares a constructor, copy constructor and destructor, all empty: each default-constructed vector then gets its
  own 16 bytes of frame.
- **A serialized `bool`** is 4 bytes in memory and 1 byte on the wire.

## From the parallel workers (2026-12-27)

- **`va_start` through a real `va_list`** (src/stdarg.h) gives retail's stack slot for the argument pointer; `__builtin_next_arg` in a `void *` does not.
- **A buffer cleared "inline" may be a few `long` fields**: `sd zero` in a row, in a constructor, are 64-bit members set to 0.
- **A maximum whose operand is computed twice** in retail is a macro, `#define MAX(a, b) ((a) > (b) ? (a) : (b))`, not an inline function.
- **A call that is not turned into a tail call** although its value is unused: the callee returns something the caller tests or drops.
- **src/engine is compiled with `-G0`** (since 2026-12-28): a draft there that needed small data to be addressed with `lui` may simply match now.
- One variable declared above several loops, instead of one per loop, changes the scheduling around calls and the registers: try it when instructions
  sit on the wrong side of a `jal`.
- Elements of a small class type give `(base + offset) + index` addresses where a plain array gives another order (`RouteWay` in route.h).
- An early `return` in an inline function gives the reversed float compare (`c.lt.s` / `bc1t`) that an `if` around the block does not.
- The last step of a function in front of the others, with a jump over it: the original was a loop left by `break` (BSAFE's error handling). Needs the owner's yes.
- `list[i]` and `*p++` give different loops: if retail tests the first element through the original pointer, it was an index.
- A callee that cannot throw changes the delay slots before calls to it: the C library's names (malloc, free), `throw()`, or a function defined above in
  the same file.
- With `-G0` the `extern int x[]` trick for globals is wrong: plain variables match.
- An address built as base + (index * size + 16n) + a small offset: the struct has a 64-bit member, or the array's real offset differs.
- The engine mostly sets one `result` variable in every branch and returns once.
- For the operand order of `addu`, use an inline accessor that returns a reference.
- `addiu a0,gp` for a text next to `lui`/`addiu` for the same text: retail used a literal, not an extern array.
- A C function declared `int` instead of `void` changes the argument order and the free registers around its calls (commProcessReal).
- A 16-byte gap in the frame can be natural: passing `obj->pos` by value leaves one, passing a named local does not.
- v0 and v1 swapped near a call: the callee was declared `void`, or had no prototype.
- Error handling written out at every place, instead of behind one `goto`, gives the variables more uses and so other registers (AlgaChoiceChoose).
- Creature msg_runs go quickly from a matched sibling: the states, sounds and the death code are the same text.
- Random numbers through two small helpers (randSigned calls randf) keep constants inside a loop; with one level they move out of it.
- Runtime code where only branch-likely bits or alignment nops differ: try -fexceptions. Check target constants in headers (FLT_ROUNDS) before suspecting another version.
- Static functions that are missing from retail's symbols and inlined everywhere: the file was compiled with -O3 (the GSM library).
- Engine (-finline-functions): callers stand above the small functions they call; a call that retail expands needs its callee above it.
- `int` instead of `void` as a callee's result moves a value from v0 to v1.
- Copies by single words: the class has a copy constructor written out. A vector passed at offsets 0/4/8 from a kept pointer: a member function.
- A 4-byte flag typed `bool` or `enum` instead of `int` changes which loads retail keeps across a store.
- A search loop with its test in the body (`for (;; i++) { if (!x[i]) break; ... }`) is not turned into a pointer loop.
- An inline function that writes through a pointer (`add(&at, a, b)`) keeps retail's store and reload.
- Locals of basic types in separate scopes share a stack slot; Point3 locals do not.
- An offset such as 768 + 16 instead of 784: a nested struct.
- `if (a) { fail; return 1; } if (b) { fail; return 1; }` instead of `if (a || b)` lets GCC rotate and count down the loop that follows.
- The true type of a global array (`char *names[256]`, not `int *[]`) decides the order of the stores next to it.
- Switch cases tested as 1, 2, 3 with `slti 2` between them: there is also a `case 0`.
- One function-level `int i` for a loop and for a later result gives both the same register; a block-local `int t` per case changes them.

- A callee defined above its caller in the same file changes the caller's delay slots (`beqz` or `beqzl`). Try it on a draft whose only difference is a likely branch.
- The items in `PlayerGold::InventoryPage` are `item::description`, 8-byte aligned (net.h, `#ifdef PLAYER_ITEMS`).
- Index array members directly (`p->equipped[i] = ...`), not through a cast address: this gives retail's split address.
- `rand() % 2 != 0` keeps the `sltu` that `rand() & 1` loses.
- A temporary computed at the top of a loop body is moved out of the loop; lower down it stays.

- A minimum from inline assembly also shows where a repeated `lui` before a join is kept: GCC does not merge delay slots across assembly.
- A field read through its struct type is scheduled past int stores; the same read through a `char *` cast is not.
- Tables in .rodata must be declared `const`: it changes the order of the loads.
- Particle code is mostly `at += push`, `scaleTo(&push, &v, s)` (item.h) and a random point in the unit sphere, by reference or by value: which one decides the addressing.

- Whether a called function returns void or int changes the registers of the code after the call: check the declarations of the callees first.

- VIQWord is a union: access through it aliases everything, so pointers are read again after each store.
- `a < 0 || b` against two separate ifs decides whether constants move out of the loop in an expanded function.
- The same call at the end of every switch case keeps the loop's increment from moving in front of it.
- `x + 1 < 2` (unsigned) in retail: `x != -1 && x != 0` as a condition of its own.
- Sequence numbers that wrap are compared in inline functions with `unsigned short` parameters: only this keeps the widened values for later.
- `memcpy` of 4 bytes between stack structs gives lw/sw, a struct assignment lwl/lwr.

- If retail reads every pointer again after one store, the member that is stored is in a union.
- A named reference to a local (`const Point3 &dir = way *= k`) gives 4(sN) addressing instead of sp offsets.
- min.s/max.s with the operands always in the order of the arguments point to the assembly helper, also without a constant.
- Even an unused change of a type in a shared header can break matched functions elsewhere: compile every file that includes it.

- `% 4` in a small inline function used twice in one expression stays `srl; sll; subu`; written directly it becomes `andi`.
- GCC takes a global scalar and a struct field reached through a pointer for separate and reorders them: where retail keeps the order, the access was not through a struct.

- An `extern T a[]` without its size keeps an indexed load out of the delay slot; with the size the load fills it.
- One pointer variable reused for several arrays gives other load and store orders than one variable per array.
- `memset(this, 0, sizeof(*this))` in a constructor stays a call; on a local array it is expanded.
- A function can be exact itself and still shift its neighbours: try it live in its real file.

- Whether a small callee is defined before or after its caller decides if it is expanded: plain functions in retail's address order can match where inline functions in the class do not.
- `*REG |= x` on a volatile register is read again inside an expanded inline function, but not when it stands directly in the function.
- A wrong `long` as a return type can hide a missing tail call.
- `/` in place of `/=` on a local decides whether a short is loaded again after a call.

- Plain arrays with an initialiser (`float cube[3][2] = { ... }`): the compiler fills a temporary and copies it. Try it where a copy with ldl/sdl is not explained.
- Blends are a macro, LERP(a, b, t) ((a) + ((b) - (a)) * (t)): 56 + (10 - 56) * old is retail's old * -46 + 56; as an inline function it does not come out.

- An exchanged pair of registers behind a call may be the declared result of the function called: scePrintf returns void.
- A register that seems to live too long may be an argument the draft lacks.
- Colours in the HUD come from one macro: `(b | (r << 16 | g << 8)) | a << 24`.

- A loop limit that is a separate copy set just before the loop: the source repeats the whole expression in the loop's test.
- 0.0 in the register of a later variable: that variable was declared with the value 0.
- Two enum members of the same type make the compiler read again after a store; int against enum does not.
- A const static member lets a load leave a loop across calls.

- Packet code: use the globals directly instead of copying them into locals; put a VIF code together in steps (`code = ..; code |= ..;`); `(w - 1) << 4`, not `* 16`.
- `id == -99 && sub == 0` is merged into one comparison; two `continue` statements keep it apart.
- If one branch differs only in being likely or not: put the function that stands above it in retail above it.

- The compiler fills delay slots and chooses likely branches differently when it has already seen the definition of a function called behind the branch. Where only such places differ, put the caller behind that callee in one file, as in retail.

- **The compiler cuts decimals off instead of rounding:** retail's 0.0999999940 is `0.1f`; `0.099999994f` gives one step too little. A comparison of the instructions does not show it, livecheck.sh does.
- A helper's parameter that is constant at the call can be `const`: its test is then decided at once and leaves no label.
- If a store sinks below a load, check the type of the field.

- **A callee in front of its caller must have a real body** to have its effect on the caller's branches; an empty definition shows nothing.
- -DNONMATCHING also switches on declarations in shared headers: judge a draft that is nearly exact with the guard opened in its file only, too.

- **-fcheck-new (engine):** write plain `new X(...)`; retail tests the result of every new.
- The compiler orders some tables by the memory addresses of names: an unrelated declaration can change a function (viwndgenericrenderer_key.cpp: do not touch its declarations).
- An address that is split oddly (this+8, then +0x1A0) means the layout of the struct is wrong.
- A literal given to an inlined function is loaded late only if the parameter is const, in the class's declaration too.

- **Containers and strings of the engine:** include the real <string>, <vector>, <map>, <queue> (src/lib/libstdc++-2.95.3) instead of extracts. Put the user of a container into the same file, in retail's order: which small
  functions are expanded in the instances depends on it. The real type matters: GenericAPICore's list is a queue<>, not a deque<>.

- **SDK code: a typedef and the tag of its struct are different types** when ee-gcc2.9 decides whether two pointers can overlap (sceSifRegisterRpc: one word).
- SDK globals that an interrupt callback shares are volatile; the sign is a load right behind the store of the same variable.

- **The compiler's output depends on the memory layout of the machine** (tables ordered by address). tools/ee-run selects the layout of old Linux; never start ee-gcc without it. Drafts from before 2026-12-29 whose rest seemed to change
  with unrelated declarations deserve another comparison.

- Small member functions that only return a field decide the order in which arguments are evaluated; the type of a field (bool, enum, int) decides which stores may pass which loads.
- Write the complete header of a unit: it gave the exact result where a partial one did not (realmgatewayapicore.cpp; check that file after any change of realmgateway_core.h).

- A state is an enum, not an int: `state != REALM_HOST` then gives retail's xori and beqz.
- `x % 30` with a division check (`break 7` behind `li v0,30`): 30 came in as a parameter of an inline function.
- memcpy of a known size into a member of an 8-aligned object uses ld/sd, the assignment of a struct ldl/sdl. Local ints of separate blocks share a stack slot, local arrays do not.

- **VU0 code (engine): inline functions with asm statements** that hold only instructions C++ has no words for (v*, lqc2, sqc2, qmtc2, qmfc2, cfc2, ctc2); everything else stays C++. `#define VIMATRIX44_CTOR` before vimath.h where retail has
  `vsub.xyzw vf4,vf0,vf0` and four sqc2 behind a clearing loop.

- A `const int` parameter of an inline function is inserted like a literal; a plain `int` parameter stays a variable in front of the loop (setCamera).
- Fields inside an anonymous union are scheduled differently from plain shorts; `list[n]` in the condition and again in the body keeps both loads, a walking pointer merges them.

- Check the content of a draft before calling the difference "only registers": displayItemStats and shopUnpackToGrid had such notes and real mistakes behind them.
- One variable shared by several blocks gets another register priority than one per block. Declaration order gives the stack slots, assignment order the instructions.

- `if (a >= b) return a; return b;` in an inline function keeps the branch; `?:` becomes max.s or min.s. If the last case of a switch has no break, its last call stays a jal.
- Never compare strings in a listing that collapses spaces (DrawMainMenu has three in a row).
- An invented virtual function in front of the destructor suppresses the table and the type description: read retail's _vt$ first.

- The compiler empties its table of known addresses after 1000 of its own instructions: in long functions the number of small steps in front decides what is computed anew (count them in the .jump dump).
- A constant loaded only where it is compared, in rotating registers, was a row number or a subscript earlier. Both arms of a choice hold all their stores, and the compiler joins the equal ends.

- Before a union is put in to explain a load that stands behind a store: try -fno-strict-aliasing for the whole library (Logitech's keyboard). An enum instead of an int has the same effect for one field (sceMpegDemuxPssRing).

- A helper that returns whether it succeeded compiles differently from a void one, even when nobody uses the result (setAttribute). If retail loads a value from the stack again although a register still holds it, a block ended in between.
- `else if` with the last condition written out differs from a plain `else`. Old notes that naming a field breaks a function may be out of date since the memory layout is right.

- If retail loads a member again behind a store into an int array, the member itself is an int. `v[1] = 0.0f` (operator[]) gives sw zero, `v.y = 0.0f` swc1. `if (f() >= 0) { ...; return 0; } return -1;` turns bltz into bltzl.

- Packet::vif is an int *, cur an unsigned *: retail keeps vif in a register across stores to cur, which works only if the types differ (modelDrawShadow).
- Retail's 0x3eaaaaaa is `0.33333333f`, 0x3eaaaaa9 is `0.3333333f`. If a value needs a copy that survives to the scheduler, look for a second variable (`int start = ..; for (int n = start; n < end;)`).

- Tools for names: build/t/search/ren.py (renames a field by asking the compiler), lits.py (writes out texts), cmpobj.py (compares whole objects before and after). Retail's own debug texts and attribute names are the best source for names.

- When a draft is a few instructions off and forms do not help, read the compiler's dumps for the reason (build/t/search/rtd.py), and ask: how many returns, which type has the field, what stands the same in both arms, which constant has a local of its own?

- A fifth cause: the place of ONE statement. In a straight run of stores two swapped registers can be a tie that one statement decides: move every statement to every place (a few minutes) before trying other forms (Boat::set, SkulBoat::set).

- Engine classes: one header each, with the complete class. When a draft is close, include the complete class first: partial texts hide causes (_VIAlert, GetLocalTime).

- Nameless data (D_...) was mostly source: a local array with initial values, or a strcpy/strcmp the compiler expanded. Only three addresses lay inside a named object. Tools: build/t/search/sigs.py (stale drafts by name and parameters), cntf.py (uses of nameless fields per struct), nmall.py (compiles every file with drafts).
- The scheduler of this compiler counts the memory accesses in a straight run: the first store that finds more than 32 waiting becomes a barrier for every access around it. One access more or less in front moves the barrier and changes order and registers far behind. Suspect it when a long run of loads and stores goes wrong far from the real difference; build/t/search/memc.py prints the count (getNewRotAndPos lacks 4 in front, getTweeks 2).

- A constant that is only compared, but loaded long before the comparison, comes from a variable that holds it (CalcRadialLoc).

- Merging partial classes: compare the compiler's own offsets before and after (finds classes counted from a wrong base size); the argument of a destructor call tells a base (0) from a member (2); replace enumerators by value, not by name; a renamed field can meet a parameter of the same name (`length = length` compiles).
- Still written out in three engine files or more: about 250 classes. Order for later: pads, sound, string table, material and surface; private container texts; GUI and windows; collision, particles, spell effects; sprites; VIESFParse; VIRaster, VIScene, VICamera, VIWorld and VIStation last.

- Names still worth doing: Creature f100 (the frame in which a state ends; the header gives it another type, so read all monsters first), AnimFrame, TexCacheEntry, Camera f34, WaveEntry, MCConfig, the skill tree's Props; the classes in staticfire, web, skilldarkness, webtraprun, jumpgate, vampirelordrun, critter. Renaming: an entry of tools/fakematch_exceptions.txt is matched by the text of its line; names inside macros are not seen by ren.py; read the comments of changed declarations once at the end.

- Causes that a search can try: a reference as the name for a part of an object that is used more than once; a constant kept in a variable; if/else for an early return (a `goto` to the shared return finds the place); a variable declared in the arm that uses it; a statement moved anywhere. build/t/search/causes.py does all of them, alone and in pairs.

- More causes: stores through a union are never moved across other stores (packets for the graphics chip: use VIPacketWord; found when no order of the lines changes anything); one variable that serves for two things one after the other (the same register for both); an element written out each time instead of a reference to it; `a > b` with the arms turned.
- lumpLoad: retail stores through $zero in the branch for a missing file. The compiler uses a register it knows to be 0 there unless the branch can be reached in two ways: something stood there that left no code.

- When no order of the lines changes anything, a type is wrong, often one the draft does not name: a member set by an inline constructor, the result of a called function. build/t/search/htypes.py tries other types for all members and results in front of a draft; contra.py lists declarations that contradict the definition in another file: run it first.

- A draft that is far off although it looks right may be wrong: read retail's branches and what each returns before looking for forms (VIRaster::Cull). A return value that is set at the start of the function is a variable for the result. d.x and d[0] of a vector give different code (d[0] is read back from the stack): try both, line by line.

- The result types of the called functions count together: build/t/search/rets.py tries them one by one, in pairs and all at once; contra2.py compares every declaration in front of a draft with the definition, in the libraries too (result and parameters).

- One jump goes further in ours than in retail (retail makes a test again whose result is known): GCC threads such jumps before the second cse, if both tests read the same register by then. Retail read the value through a second variable set behind both, or through an inline accessor (raw.Size() for raw.size). If the jump goes TO a store instead of past it, the draft lacks an else arm (VIEnvRay::Init).

- Two saved registers swapped: one of the variables is used once more in retail where no code remains of it, for instance a further case with the same code as the default (VIWndSplash::OnMessage). Retail goes past a later test after each call that settles it: the part is an inline function which returns there. Only the zero check remains of a remainder: the divisor stands in a variable.

- Two labels on one case (case 0: case 1:) and two cases with the same code are not the same for the compiler: the registers of the rest of the function change (VIEESurfCache::CalcCacheInfo).

- An instruction in the delay slot of a jump may come from in front of the test: a statement that the draft has inside the if stands before it (VICollide::Collide).

- A tested field behind a small inline function (bool HasMark() const { return mark != 0; }) changes three things: the compiler does not know the field's value behind the test (no register shared with a constant), it loads the field again, and the jump counts as even, so that its delay slot is filled from the target (beqzl for beqz). VIGUIObject::Render, VIGUIToggleButton::Render.

- Retail computes a member's address again in one arm only: the inline function takes the object (or is a member function), not a reference to the member (VIObjFile::WriteFileHeader).

- A draft that is right but for one hoisted address (g + 12) and a swapped branch had a real mistake: read the direction of each branch in retail first (drawNewestQuickSpellMenu, `if (!inBook)`). An empty delay slot behind `la $4,symbol`: the assembler did not know the symbol's size (--externs-behind).

- GCC groups a long chain of ORs of 64-bit values anew: the pairs in retail's code are not the pairs of the source. With up to six parts all orders can be tried (VIEESurfCache::Set: one of 720 fits). A draft that is nearly VIFile::Write in its second half calls VIFile::Write, which was inlined because it stood in the same file. build/opposite.py: jumps that go the other way than retail's at the same place show mistakes in a draft's logic.

- A copy of a variable that lives on in retail (move s0,s5) although both have the same value: GCC replaces the older of two equal variables by the newer one where that is used last, within one stretch of code, and the newer by the older elsewhere (updateAnimation). build/numbers.py lists the instructions of all drafts that differ from retail's in a number only.

- Loads of the same fields through another pointer than in the draft (0(s0) for 16(s1)) come from an inline function that gets the addresses: look for one in the headers first (distSq, dist2D).

- build/calls.py compares the functions a draft calls with those retail calls; build/handmade.py lists distances and lengths written out by hand. A file of its own for a function that calls a neighbour which is inlined otherwise (VICollRay::Skitter).

- `x = A; if (c) x = B;`, `if (c) x = B; else x = A;` and `if (!c) x = A; else x = B;` give different code, also far from the place (which part of an address is kept in a register): build/defaults.py tries all three, two steps deep.
- A part of an expression that is stored in a variable which also serves something else (build/reuse.py): the forms it finds may be nonsense or change behaviour, but they show where the cause lies.
- A value worked out in steps in one variable (`width = maxX - minX; width = (int)(width * k + 0.5f) * 12.0f;`) keeps one register through the steps and changes the order of the loads.

- GCC steps a pointer through an array (`out[n]`) only when the loop counts n in one place; a second `n++` (at an early exit) keeps the address worked out each time.
- The sign of a character extended again for every comparison: the source reads `*p` each time, a variable is extended once.
- A part that is left out as a whole when its first test fails, with a pointer kept in the register it was read through: an inlined member function that begins with that test.

- A minimum as `a < b ? a : b`, as if/else, and as a preset with `if` give different registers far from the place (fontPrintWrapu: 102 instructions down to 35 by that alone).

- **A loop that left no code** (zero passes, or left by `break` in the first pass) stops the scheduler and keeps two arms of an `if` in their order. To find the place, put `do {} while (0);` at each statement boundary of a draft and compile each form. Then look for the plain cause at that place: a loop over a count of 0 (VIRaster::EnableAllDirLights), a `while` that ends with `break` (worldPlotRouteProcess), or a dead store such as `file = 0;` behind `delete file;`.

- **C or C++**: when only a likely branch differs and the function has a plain name, compile the file as C (strFileOpen, ezNetCnfGetCombination).
- **A flag** as `int f = 0; if (x) f = 1;` gives other code than `x ? 1 : 0` and `x != 0` (VIEESurfCache::ConstructDMAPacket).
- **The type of a member decides which stores the scheduler may swap**: a pointer in place of an int gave retail's order (VISurface::CalcSurfaceOffsets).

- **An enum member has its own alias set** in GCC 2.96: its store can pass a store to an int member. If one store stands elsewhere, try an enum type for the field (Lump.allocated).
- **The address of a Point3 temporary in or out of a loop**: `Point3 d(a.x - b.x, a.y - b.y, a.z - b.z);` gives the address a shorter life than `Point3 d = a - b;`, so the loop pass decides differently (routeDistance).

- **A second build tells two exact forms apart.** Compile the retail source with -G0 and compare it with the European executable (SLES_523.25). A form that is exact in retail and not there is probably not the original one (routeMakeLattice, subfontPrintu, routePlot).

- **A constant in a local variable is not the same as the literal** (`int rows = 3`): declared at the top, the first cse pass does not know it at a loop further down. A test at the loop's entry then lives longer, and addresses are not shared (drawNewQuickSpellMenu).
- **Everything behind a new function sits too low in the build**: retail has data between two functions, often a file name. Name it in config/static_funcs.txt (`unk_<address>`, "after <function>"). tools/match.py cannot see this, only the full build does.

- **The game's times come from a frame-rate constant.** Europe runs at 50 pictures a second, and its numbers show how the source was written: in `Player::drinkPotion` 240, 120 and 0.49999999 are 200, 100 and 0.59999996
  there, so they are 4 s, 2 s and `30 * (1/60)`; 1/480 is `0.125 * (1/60)`. `Web::run` has 1/60 and 30 against 1/50 and 25. Put 50 for 60 before a draft is compared with Europe.

- **What Europe says about open drafts** (all measured on 2026-12-30; none is solved by it yet):
  - `shopInventoryGridRun`: `mode = 2` stands in the slot of the call *before* msgInventoryGridDropItem in Europe, and nothing separates the two calls there. The empty macro of the draft is a stand-in for something else.
    Without it the code after the slot has Europe's order of loads (stoneColumn early), but the USA build then has `mode` too early.
  - `Vehicle::getNewRotAndPos`: the pointer to `spin` is taken after the three additions, not before (retail adds through `this` and uses the pointer only for changeOrientation). Left: `up` is set too early.
  - `Player::drinkPotion`, `Web::run`, `wallAndObjectSteering`, `gameBuildCollisionPlanes`, `spawn`, `drawTrails`: Europe differs from the draft in the same instructions as the USA build, so the source differs, not the registers' luck.

- **A function that was compiled just before counts**: behind a very short function the combine pass drops a sign extension that it keeps behind a long one. If only that differs, put the function where retail has it (fontPrintWrapCentered).
- **The size of a loop decides whether a constant is moved out of it**: code that stands in an arm which leaves the loop counts as part of it. Put it behind the loop, reached by `break` (soundSetAmbientData: 258 instructions against 247).
- **An array with an initialiser list and compound assignments** (`short colour[4] = { r, g, b, 0 }; colour[0] *= scale;`) give other registers than single stores and loads into locals (setDirLight).
- **A row of calls whose results are not used** is a small function inlined with its result ignored (spawn: getVariableradius); the file then needs -finline-functions.
- **The parameter itself may be the pointer that walks**, with a copy of its first value kept for later (spawn).
- **A low-priority assignment goes to the first free issue slot of the first scheduler.** If it stands a call too early or too late, count the instructions of the block at that pass (build/ready.py prints the cycles): one more or one less, also one that leaves no code, moves it.

- **malloc and calloc by their C names**: GCC then knows that the block overlaps nothing and that the call does not throw. `__wrap_malloc` written out loses both (lgCodecOpen, s_mp_mul_2).
- **A pointer or an integer for the same field** decides whether the scheduler may swap its store with others (scePadPortOpen, sceSifInitCmd).
- **An inline function where the draft has a macro**: a parameter changed inside keeps cse from sharing a product between the calls (_initRefImages).
- **`if (a && b) x = 1; else x = 0;`** puts the 0 behind the constants of the test; `x = 0;` in front of it does not (_getAllRefs).
- **A function that is declared void although it returns something** moves registers behind its call (sceGsResetGraph).
- **Updates at the end of a loop body, behind an if/else**: the scheduler moves them up in front of the arms, so the listing shows them too early (drawTrails).
- **A parameter that is changed and a local variable of its own** rank differently for registers through the whole function (map::draw: originX, originY).
- **An assignment that does not cross a call although nothing holds it back**: a basic block ended there when the first scheduler ran. Look for a second test of a condition that is known by then (`if (done) a(); if (!done) return; b();`): its jump goes only after scheduling (shopInventoryGridRun). An empty macro or a loop note gives nearly, but not quite, the same code.
- **Operand order of an `or` with a 64-bit value made from an int** (`address << 32 | size`): combine folds the sign extension into the `or` and puts it first. If retail has it second, the *loop* pass did the folding, which keeps the order: it puts a value that is used once and does not change in the loop straight into the place of its use. So the size has to be constant in the loop for the compiler: one expression, not `size += 15; size >>= 4;` in steps (map::draw).
- **Whether the loop pass moves an address out** depends on lifetime x savings against the size of the loop, twice over. The .loop dump (-da) prints both for each candidate ("life 5, savings 2 ... not desirable / moved to"): change the order of the parameters or statements until each one falls on retail's side. In map::draw the start had to come before the end in the helper's parameters.
- **Detect a cause apart from the registers**: a search that looked for retail's exact registers threw away 703 forms that had the right operand order (build/scan.py, build/factor.py in the workers' search tools look at the pattern).
- **`row[0]` and `.x` are not the same** for a vector whose operator[] returns a reference: each index makes an address of its own, which may vanish later but orders the loads (GetLastImpactTime).
- **Small test functions** show a cause faster than the real function: about 2,000 a second (build/toys.py in the workers' search tools). Compare their instructions with those of the plain form.
- **Search with the helpers written out**: the rewrite searches only change the body of a function; an inline helper has to be written out in place first, with `Packet &q = pk;` for a parameter by reference.
- **Code filed as data.** A function that ends in a jump to another one (`j R_free`) has no `jr ra`; look for it in the pieces of config/static_funcs.txt named unk_ (rc4_init_key, cleanup3).
- **type_info functions that do not match alone.** They need their unit: with every class of the unit written with its functions inside and -finline-functions, retail's order and expansions come out by themselves (skill.cpp).
- **A loop the loop pass skips** ("multiple entry points" or "phony" in the .loop dump) keeps its constants inside. The cause can lie in the loop in front of it: `do { ... break; ... } while (1)` lets the first jump pass move the code behind it (CopySoftwareIndex in bsafe/hwchoose.c).
- **Two loads swapped near a point where the compiler collects garbage** (cc1 without -quiet: `{GC 5391k -> 985k}`): the amount of text in front of the function decides, not the function (libxml2/parser.c).
- **Tests that leave no code** can be told from their traces in the register allocation: a block border for local-alloc (creaturesteering.cpp), one step in reload's
  rotation (viradialflora_update.cpp), instructions that lengthen a life (playerctor.cpp). They come from a condition whose arm is dead (gone in life, the jump only in flow2),
  from a condition with two or three parts that nobody uses (`static inline void Check(bool) {}`; a simple one goes too early), and from variables set once to a constant
  in the arm (reload puts the constant into the uses). To test a candidate, score its neighbours too: opposite condition, other constants. If they are exact as well, it says nothing.
- **match.py compares no data.** The compiler leaves the text of a deleted call or assert in the object. A form that brings a new text has to be held against retail's
  .rodata and .sdata between the neighbouring texts.
- **A redundant store** (`v = m; if (..) { m = v; ...`) stands until reload_cse removes it, and moves the first scheduler's order until then.
