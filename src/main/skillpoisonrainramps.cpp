// SkillPoisonRain::initRamps (unit main/SkillPoisonRain).
#include "skill.h"

#ifdef NONMATCHING
// 14/26 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482FF8;
extern const float D_00482FFC;

void SkillPoisonRain::initRamps()
{
    float a = D_00482FF8;
    float b = D_00482FFC;
    f4C = 2.0f;
    f54 = b;
    f44 = 2;
    f50 = a;
    f3C = 1;
    f46 = 3;
    f0E = 1;
    f18 = 0;
    f24 = 0;
    f10 = 1;
    f1A = 0;
    f28 = 0;
    f12 = 1;
    f1C = 0;
    f2C = 0;
    f38 = 1;
    f42 = 2;
    f3A = 1;
}
#endif
