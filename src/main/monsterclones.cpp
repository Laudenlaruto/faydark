// Creature-derived clone functions (unit main/GameObject), on their own so the build names them if a header declaration moves them.
// NONMATCHING drafts: Ant 305/384, Badger 305/352, Cyclops 303/350, Ghoul 303/354, Spider 303/350, Cat 320/351 aligned. Cat has the
// retail size; the others come out 0x26-0x84 bytes larger (the Creature part of the copy is not inlined the same way).
#ifdef NONMATCHING
#include "gameobject.h"
#include "creature.h"
#include "monsters.h"
#include "cat.h"

GameObject *Ant::clone() { return new (blockAlloc(sizeof(Ant))) Ant(*this); }
GameObject *Badger::clone() { return new (blockAlloc(sizeof(Badger))) Badger(*this); }
GameObject *Cyclops::clone() { return new (blockAlloc(sizeof(Cyclops))) Cyclops(*this); }
GameObject *Ghoul::clone() { return new (blockAlloc(sizeof(Ghoul))) Ghoul(*this); }
GameObject *Spider::clone() { return new (blockAlloc(sizeof(Spider))) Spider(*this); }
GameObject *Cat::clone() { return new (blockAlloc(sizeof(Cat))) Cat(*this); }
#endif
