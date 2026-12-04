// SkillRegeneration (main/SkillRegeneration).
#include "skill.h"
#include "vec.h"

extern const float D_00482E48;

void SkillRegeneration::initRamps()
{
    f0E = 1;
    f18 = 10;
    f24 = D_00482E48;
}

int SkillRegeneration::cast(int rank, Creature *c, Point3 at, short heading)
{
    return 0;
}
