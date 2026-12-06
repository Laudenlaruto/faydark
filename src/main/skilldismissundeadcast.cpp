// SkillDismissUndead::cast (unit main/SkillDismissUndead), on its own: the HolyBolt spell is not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class HolyBolt {
public:
    HolyBolt(Point3 at, int heading, int rank, Creature *caster, Skill *skill);
};

// Starts the holy bolt; the caller gets no handle back.
int SkillDismissUndead::cast(int rank, Creature *c, Point3 at, short heading)
{
    HolyBolt *s = (HolyBolt *)blockAlloc(0xC0);
    if (s != 0)
        new (s) HolyBolt(at, heading, rank, c, this);
    return 0;
}
