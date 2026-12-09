// SkillUndeadShield::cast (unit main/SkillUndeadShield), on its own: SpellUndeadShield is not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class SpellUndeadShield {
public:
    SpellUndeadShield(int rank, Creature *caster, Skill *skill);
};

int SkillUndeadShield::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellUndeadShield *s = (SpellUndeadShield *)blockAlloc(0x64);
    if (s != 0)
        new (s) SpellUndeadShield(rank, c, this);
    return (int)s;
}
