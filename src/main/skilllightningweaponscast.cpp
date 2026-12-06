// SkillLightningWeapons::cast (unit main/SkillLightningWeapons).
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class SpellLightningWeapons {
public:
    SpellLightningWeapons(int rank, Creature *caster, Skill *skill);
};

// Starts the lightning weapons spell for the caster.
int SkillLightningWeapons::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellLightningWeapons *s = (SpellLightningWeapons *)blockAlloc(0x24);
    if (s != 0)
        new (s) SpellLightningWeapons(rank, c, this);
    return (int)s;
}
