// Unit main/Innoruuk: only the parts the decompiled functions use so far.
#ifndef INNORUUK_H
#define INNORUUK_H

#include "gameobject.h"
#include "creature.h"

extern _texture *haloTexture5;

class HateProjectile : public GameObject {
public:
    char pad4C[0x54 - 0x4C];
    ListHead chain;             // 0x54: the objects the shock already went through (node object at 0xC)
    int endFrame;               // 0x58: the frame the shock ends on
    char pad5C[0x70 - 0x5C];
    int alreadyChained(GameObject *o);
    void msg_draw();
};

#endif
