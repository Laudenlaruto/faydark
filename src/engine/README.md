# Snowblind engine (`.srs` module, `VI*` classes)

The engine Champions of Norrath is built on: 3,746 functions in the `.srs` code region (symbol map
subsystem "Snowblind engine"), C++ classes named `VI*` (`VIRaster`, `VIScene`, `VIMatrix44`, `VIBBox`...).
All but 50 are matched (`config/decompiled.txt`); functions that do not match yet stand in their file inside
`#ifdef NONMATCHING`, with a note on what differs.

Files are named after the unit of the symbol map (`srs/VIBBox` -> `vibbox.cpp`). A unit is often spread over several
files (`viraster.cpp`, `viraster_primbuffer.cpp`...), for example because a function is inlined into a neighbour when both
stand in one file. Shared types are in the headers (`vimath.h`: VIVect3, VIBBox). `service/` holds the online services
(RealmService, GenericAPI).

## How it was built

**ee-gcc 2.96 at the game's flags** (`-O2 -ffast-math -fno-exceptions`) **plus
`-mcheck-zero-division -finline-functions -fcheck-new -G0`** (the engine never addresses data through `$gp`), assembled
with binutils 2.9-ee. The full line, the evidence and the few files that differ are in `config/cflags.txt` (`src/engine/*`).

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
- **VU0 code** (lqc2/vmul/sqc2) was inline asm or assembly in the original.

More, for the whole project: [docs/matching-notes.md](../../docs/matching-notes.md).
