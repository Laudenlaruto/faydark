// Unit main/Innoruuk: only the parts the decompiled functions use so far.
#ifndef INNORUUK_H
#define INNORUUK_H

#include "gameobject.h"
#include "creature.h"

extern _texture *haloTexture5;

class Skill;

class HateSoul : public Projectile {
public:
    int f54;                    // 0x54: the frame it ends on
    Point3 dir;                 // 0x58
    Light light;                // 0x64
    int fA0;                    // 0xA0
    int fA4;                    // 0xA4
    int fA8;                    // 0xA8: its trail
#ifdef NONMATCHING
    HateSoul(Point3 pos, Point3 dir, int h, int unused, int a);
#endif
};

class HateBeam : public GameObject {
public:
    ListHead segments;          // 0x4C
    char pad50[0x68 - 0x50];
    Light light;                // 0x68
    Skill *skill;               // 0xA4
    int f_A8;                   // 0xA8
    int endFrame;               // 0xAC
#ifdef NONMATCHING
    HateBeam(int a, Point3 from, Point3 to, Creature *target, Skill *skill);
#endif
    ~HateBeam();
    void msg_run();
};

class HateProjectile : public GameObject {
public:
    char pad4C[0x50 - 0x4C];
    ListHead candidates;        // 0x50: the objects the shock may jump to (node object at 0xC)
    ListHead chain;             // 0x54: the objects the shock already went through (node object at 0xC)
    int endFrame;               // 0x58: the frame the shock ends on
    char pad5C[0x144 - 0x5C];
    Light light;                // 0x144
    char pad180[0x182 - 0x180];
    signed char maxChain;       // 0x182: how many jumps it may make (0 for a single one)
    signed char chainCount;   // 0x183: the jumps made so far
    float range;                // 0x184: the squared distance a jump may cover
    ListHead hits;              // 0x188
    int alreadyChained(GameObject *o);
    void buildShockChainList(Point3 *from);
    void msg_draw();
};

#endif
