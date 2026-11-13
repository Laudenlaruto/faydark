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
- **VIVect3's default constructor zeroes** (retail stores zeros into a default-constructed local before
  assigning it: VIPlane::operator()), and it has a cross product (`^`), `*=`, `Set`.
- **Small inline vector methods are real**: `min.ScaleAbout(c, s)` (VIBBox/VIBRect::Scale) works on the
  vector through a pointer, which loads both components before storing either; the same arithmetic written
  out in the caller interleaves them.
- **The degenerate case comes last**: `if (denom != 0) { ...; return 1; } t = 0; ...; return 0;`
  (VIPlane::RayIntersection, LineIntersection).
- A `?:` folds into `min.s`/`max.s` unless an operand is an `operator[]` call (`d[i] < t ? t : d[i]` branches).
- Retail's own bugs stay: VIBRect::Store never reads max.y.
- **`#pragma interface`/`#pragma implementation`**: small methods inline in the header (VILList's Remove,
  AddTail...) are inlined into the others yet also emitted as global functions in the unit's file.
- **Matrices index through `operator[]`** (`row[i][j]`, `hpr[i]`): retail keeps the unfolded element
  pointers in saved registers across calls (RotateHPR, ConvertToEuler*). Per-row work goes through inline
  VIVect4 methods (`row[i].Add(a.row[i], b.row[i])`).
- **VU0 code** (lqc2/vmul/sqc2) was inline asm or assembly in the original: those functions stay asm.
- Unsolved, for the permuter: the store order of the quaternion-to-matrix builders (Rotate, UnitRotate,
  Transform(VIQuat...)), and the box classes' Intersect and DistanceSquared.

## Units

| Unit | File | Functions |
|---|---|---|
| `srs/VIVect3` | `vivect3.cpp` | 7/7 |
| `srs/VIBBox` | `vibbox.cpp` | 12/20; Transform x2 (now possible: VIMatrix44 is in) and the segment test to do |
| `srs/VIPlane` | `viplane.cpp` | 3/5 |
| `srs/VIRect` | `virect.cpp` | 11/13 |
| `srs/VIBRect` | `vibrect.cpp` | 9/13; Transform waits for VIMatrix33 |
| `srs/VILList` | `vililist.cpp` | 17/20 (`#pragma interface`/`implementation`) |
| `srs/VIFrustum` | `vifrustum.cpp` | 7/9 |
| `srs/VIMatrix44` | `vimatrix44.cpp` | 26/34; Mul(float) and BlendAccum x2 are VU0 inline asm |
| `srs/VIMatrix44_2` | — | VU0 assembly (Identity, Zero, Mul, Invert...): stays asm |

The engine's core units are queued for the agent in config/decomp_queue.txt (vectors, boxes, planes,
rects, lists, quaternions, matrices, strings) ahead of the classes that use them.
