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

// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillShock::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 0x39;
    rampRate[0] = 6.999896f;
    rampLevel[1] = 5;
    rampBase[1] = 1;
    rampRate[1] = 0.332996f;
    rampLevel[4] = 1;
    rampBase[4] = 0x20;
    rampRate[4] = 5.999881f;
    rampLevel2[0] = 1;
    rampBase2[0] = 2;
    rampRate2[0] = 2.000002f;
    rampLevel2[1] = 10;
    rampBase2[1] = 1;
    rampRate2[1] = 0.1f;
}
