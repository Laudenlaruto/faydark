// SpellSummonSkeleton::run and SpellHammerOfWrath::run (units main/SkillSummonSkeleton, main/SkillHammerOfWrath). Like
// skillcancast.cpp it includes creature.h, which owns Spell, so the spells are declared here by what they define.
#include "creature.h"
#include "vec.h"

// Once its work is done (f18 stays 0) the spell removes itself.
class SpellSummonSkeleton : public Spell {
public:
    int f18;                    // 0x18
    void run(Point3 p, short heading);
};

class SpellHammerOfWrath : public Spell {
public:
    int f18;                    // 0x18
    void run(Point3 p, short heading);
};

void SpellSummonSkeleton::run(Point3 p, short heading)
{
    if (f18 == 0)
        delete this;
}

void SpellHammerOfWrath::run(Point3 p, short heading)
{
    if (f18 == 0)
        delete this;
}
