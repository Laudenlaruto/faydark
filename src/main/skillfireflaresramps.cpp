// SkillFireFlares::initRamps (unit main/SkillFireFlares).
#include "skill.h"

#ifdef NONMATCHING
// 20/22 aligned, same size: the scheduler hoists a `= 1` short store, retail keeps source order.
extern const float D_00482A84;
extern const float D_00482A88;
extern const float D_00482A8C;
extern const float D_00482A90;

void SkillFireFlares::initRamps()
{
    float a = D_00482A84;
    float b = D_00482A88;
    float c = D_00482A8C;
    float d = D_00482A90;
    f18 = 86;
    f30 = d;
    f24 = a;
    f10 = 7;
    f1A = 32;
    f28 = b;
    f1C = 8;
    f2C = c;
    f1E = 1;
    f0E = 1;
    f12 = 1;
    f14 = 1;
}
#endif
