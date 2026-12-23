// SpellSummonSkeleton's constructor (unit main/SkillSummonSkeleton), on its own: Spell's inlined base constructor is not
// declared in the shared headers in a form that fits (same arrangement as spellconvertundeadctor.cpp).
#include "list.h"
#include "vec.h"

extern unsigned int syncRandState;

class Creature {
public:
    char pad00[0x10];
};

class Skill {
public:
    char pad00[0x60];
};

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(int r, Creature *c, Skill *s)
    {
        rank = r;
        caster = c;
        skill = s;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellSummonSkeleton : public Spell {
public:
    ListHead minions;           // 0x18
    SpellSummonSkeleton(int rank, Creature *c, Skill *skill, Creature *minion);
    virtual ~SpellSummonSkeleton();
    virtual void run(Point3 p, short heading);
};

// The spell keeps the skeleton it was made for.
SpellSummonSkeleton::SpellSummonSkeleton(int r, Creature *c, Skill *s, Creature *minion) : Spell(r, c, s)
{
    if (minion)
        listOnewayLink(&minions, (ListHead *)minion, minion);
}
