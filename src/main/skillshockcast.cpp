// SkillShock::cast (unit main/ShockProjectile), on its own: the ShockProjectile class is not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;

class ShockProjectile {
public:
    ShockProjectile(Point3 at, short heading, GameObject *caster, Skill *skill, int rank);
};

// Starts the shock projectile; the caller gets no handle back.
int SkillShock::cast(int rank, Creature *c, Point3 at, short heading)
{
    ShockProjectile *s = (ShockProjectile *)blockAlloc(0x198);
    if (s != 0)
        new (s) ShockProjectile(at, heading, (GameObject *)c, this, rank);
    return 0;
}
