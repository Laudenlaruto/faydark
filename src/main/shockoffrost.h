// The frost bolt (unit main/SkillShockOfFrost).
#ifndef SHOCKOFFROST_H
#define SHOCKOFFROST_H

#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "light.h"

class ShockOfFrost : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    Light light;                // 0x58
    short rank;                 // 0x94
    char pad96[2];
    short tilt;                 // 0x98
    char pad9A[0x9C - 0x9A];
    Point3 vel;                 // 0x9C
    char padA8[0xC0 - 0xA8];
    int stop;                   // 0xC0: frame it expires
    int fC4;
    Skill *skill;               // 0xC8
    int fCC;
    ShockOfFrost(Point3 at, short heading, int rank, GameObject *caster, Skill *skill);
};

#endif
