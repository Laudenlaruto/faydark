// SkillLifeTap (main/SkillLifeTap).
#include "skill.h"
#include "vec.h"


void SkillLifeTap::initRamps()
{
    f18 = 10;
    f24 = 0.748994f;
    f10 = (f0E = 1);
    f1A = 15;
    f28 = 4.999902f;
}

int SkillLifeTap::cast(int rank, Creature *c, Point3 at, short heading)
{
    return 0;
}
