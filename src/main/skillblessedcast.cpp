// SkillBlessed::cast (unit main/SkillBlessed). Like skillcancast.cpp it includes creature.h, which owns Spell, so the
// skill and the spell are declared here by what is used.
#include "creature.h"
#include "vec.h"

void *blockAlloc(int size);

class Skill;

class SpellBlessed : public Spell {
public:
    SpellBlessed(int rank, Creature *caster, Skill *skill);
};

class SkillBlessed {
public:
    int cast(int rank, Creature *c, Point3 at, short heading);
};

// Does nothing while a blessing is already running; otherwise tints the caster and starts one.
int SkillBlessed::cast(int rank, Creature *c, Point3 at, short heading)
{
    if (c->checkIfSpellIsRunning(typeid(SpellBlessed)))
        return 0;
    c->glow.r2 = c->glow.r = 75;
    c->glow.g2 = c->glow.g = 75;
    c->glow.b2 = c->glow.b = 200;
    c->glow.pad = c->glow.a = 15;
    SpellBlessed *s = (SpellBlessed *)blockAlloc(0xFC);
    if (s != 0)
        new (s) SpellBlessed(rank, c, (Skill *)this);
    return (int)s;
}
