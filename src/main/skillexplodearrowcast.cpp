// SkillExplodeArrow::cast (unit main/ExplodeArrowProjectile), on its own: the projectile class is not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;

class ExplodeArrowProjectile {
public:
    ExplodeArrowProjectile(Point3 at, short heading, GameObject *caster, int level, Skill *skill);
};

// Launches the arrow 12 units below the given point; the caller gets no handle back.
int SkillExplodeArrow::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 9);
    at.z -= 12.0f;
    ExplodeArrowProjectile *s = (ExplodeArrowProjectile *)blockAlloc(116);
    if (s != 0)
        new (s) ExplodeArrowProjectile(at, heading, (GameObject *)c, level, this);
    return 0;
}
