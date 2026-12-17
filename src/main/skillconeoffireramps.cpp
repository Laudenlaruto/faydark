// SkillConeOfFire::initRamps (unit main/SkillConeOfFire).
#include "skill.h"

#ifdef NONMATCHING
// 11/23 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482E3C;
extern const float D_00482E40;

void SkillConeOfFire::initRamps()
{
    float a = D_00482E3C;
    float b = D_00482E40;
    f18 = 275;
    f50 = b;
    f24 = 5.0f;
    f28 = a;
    f42 = 2;
    f4C = 2.0f;
    f3A = 1;
    f44 = 30;
    f0E = 1;
    f10 = 1;
    f1A = 30;
    f38 = 1;
}
#endif
