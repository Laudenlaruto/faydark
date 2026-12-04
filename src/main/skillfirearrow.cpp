// SkillFireArrow (main/SkillFireArrow).
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;
class FireArrowProjectile {
public:
    FireArrowProjectile(Point3 at, short heading, GameObject *caster, int damage, Skill *skill);
};

// Looses an arrow from twelve units below the given point.
int SkillFireArrow::cast(int rank, Creature *c, Point3 at, short heading)
{
    at.z -= 12.0f;
    void *mem = blockAlloc(0xB0);
    if (mem)
        new (mem) FireArrowProjectile(at, heading, (GameObject *)c, getRank(rank, 20), this);
    return 0;
}
