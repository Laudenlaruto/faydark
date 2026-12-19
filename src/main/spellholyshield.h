// The Holy Shield spell (main/SkillHolyShield).
#ifndef SPELLHOLYSHIELD_H
#define SPELLHOLYSHIELD_H

#include "creature.h"

// Glows around the caster for a while; manaAbsorbOnHit is not decompiled yet.
class SpellHolyShield : public Spell {
public:
    float age;                  // 0x18: seconds since the cast
    float f1C;                  // 0x1C
    float duration;             // 0x20
    int particles;              // 0x24: particle system handle

    virtual ~SpellHolyShield();
    virtual void run(Point3 p, short heading);
#ifdef NONMATCHING
    float manaAbsorbOnHit();
#endif
};

#endif
