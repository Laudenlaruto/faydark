// Unit main/Innoruuk: only the parts the decompiled functions use so far.
#ifndef INNORUUK_H
#define INNORUUK_H

#include "gameobject.h"
#include "creature.h"

class HateProjectile : public GameObject {
public:
    char pad4C[0x54 - 0x4C];
    ListHead chain;             // 0x54: the objects the shock already went through (node object at 0xC)
    char pad58[0x70 - 0x58];
    int alreadyChained(GameObject *o);
};

#endif
