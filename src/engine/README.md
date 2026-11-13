# Snowblind engine (`.srs` module, `VI*` classes)

The engine Champions of Norrath is built on: 3,746 functions in the `.srs` code region (symbol map
subsystem "Snowblind engine"), C++ classes named `VI*` (`VIRaster`, `VIScene`, `VIMatrix44`, `VIBBox`...).
One source file per unit of the symbol map (`srs/VIBBox` -> `vibbox.cpp`); shared types in headers here
(`vimath.h`: VIVect3, VIBBox).

## How it was built

**ee-gcc 2.96 at the game's flags** (`-O2 -G8 -ffast-math -fno-exceptions`) **plus
`-mcheck-zero-division`** (config/cflags.txt, `src/engine/*`). Checked on VIBBox: Size and Center match at
-O2 and nothing matches at -Os (the upstream project's engine drafts say `-Os`: that is its tool's search,
not the original build).

## What reproduces the engine's code

- **`VIVect3` has an inline `operator[](int)`** (`(&x)[i]`). Code that indexes with constants through it
  shows retail's unfolded addressing: `addiu v0,zero,4; addu v1,a1,v0; addu v0,a0,v0` for `[1]`
  (VIBBox::Union, Contains). Code that names `.x/.y/.z` gets folded offsets, and its `a < b ? a : b` becomes
  the EE's `min.s`/`max.s` (VIBBox::Bound through `VIVect3::Min`/`Max`).
- **Per-component code is written out**, not looped (no `for (i = 0; i < 3; i++)`).
- **`VIVect3` has a user `operator=`** (retail copies vectors float by float, not with `ldl/sdl`).
- **Operand order picks the registers**: `v.x < x ? v.x : x` and `x > v.x ? x : v.x` in Min/Max,
  `min.x > b.max.x` in Intersects; a test written `if (a && b && ...) return 1; return 0;` or
  `if (a || b ...) return 0; return 1;` decides the branch layout: try both.
- Leftover 16-byte frames in leaf functions (VIBBox::Scale) come from inlined operator temporaries.

## Units

| Unit | File | Functions |
|---|---|---|
| `srs/VIBBox` | `vibbox.cpp` | 8/20 listed; Scale x2 and Intersect are drafts, 9 not written yet |

The engine's core units are queued for the agent in config/decomp_queue.txt (vectors, boxes, planes,
rects, lists, quaternions, matrices, strings) ahead of the classes that use them.
