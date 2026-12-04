// SkillPoisonArrow (main/SkillPoisonArrow).
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;
class PoisonArrowProjectile {
public:
    PoisonArrowProjectile(Point3 at, short heading, GameObject *caster, int damage, Skill *skill);
};

// Looses an arrow from twelve units below the given point.
int SkillPoisonArrow::cast(int rank, Creature *c, Point3 at, short heading)
{
    at.z -= 12.0f;
    void *mem = blockAlloc(0xB0);
    if (mem)
        new (mem) PoisonArrowProjectile(at, heading, (GameObject *)c, getRank(rank, 20), this);
    return 0;
}
