// Unit main/Web: the poison spit of the spiders; only the members decompiled so far.
#ifndef WEB_H
#define WEB_H

#include "gameobject.h"

class PoisonProjectile : public Projectile {
public:
    int modelIndex;             // 0x54: resource of its model
    int textureIndex;           // 0x58: resource of its texture
    char pad5C[0x64 - 0x5C];
    AnimationState animation;   // 0x64
    char pad8C[0xA0 - 0x8C];
    float scale;               // 0xA0
    void msg_draw();
};

#endif
