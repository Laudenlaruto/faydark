// SkillLifeTap (main/SkillLifeTap).
#include "skill.h"
#include "vec.h"

extern const float D_00482F9C;
extern const float D_00482FA0;

void SkillLifeTap::initRamps()
{
    f18 = 10;
    f24 = D_00482F9C;
    f10 = (f0E = 1);
    f1A = 15;
    f28 = D_00482FA0;
}

int SkillLifeTap::cast(int rank, Creature *c, Point3 at, short heading)
{
    return 0;
}
