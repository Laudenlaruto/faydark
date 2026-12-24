// Creature::clone (unit main/GameObject), on its own so the build names it if a header declaration moves it.
// NONMATCHING draft, 322/334 aligned, same size: only the registers of the last 24 bytes of the fx copy differ
// (retail a2,a3,t0; ours t0,t1,v0). rasolve.py finds no allocation order that changes it, and splitting
// FxCreatureState in two does not either. Cat, Generator, SmallSpider, Vampire and Teleporter share only this diff.
#ifdef NONMATCHING
#include "gameobject.h"
#include "creature.h"

GameObject *Creature::clone() { return new (blockAlloc(sizeof(Creature))) Creature(*this); }
#endif
