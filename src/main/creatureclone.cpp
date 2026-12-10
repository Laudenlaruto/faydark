// Creature::clone (unit main/GameObject), on its own so the build names it if a header declaration moves it.
// NONMATCHING draft, 303/334 aligned, same size: only the scheduling of the member word copies differs.
#ifdef NONMATCHING
#include "gameobject.h"
#include "creature.h"

GameObject *Creature::clone() { return new (blockAlloc(sizeof(Creature))) Creature(*this); }
#endif
