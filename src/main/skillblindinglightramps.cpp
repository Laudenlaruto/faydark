// SkillBlindingLight::initRamps (unit main/SkillBlindingLight).
#include "skill.h"

#ifdef NONMATCHING
// 13/25 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482EE8;

void SkillBlindingLight::initRamps()
{
    float a = D_00482EE8;
    f18 = 50;
    f30 = 0.25f;
    f24 = 2.0f;
    f1A = 35;
    f28 = 3.0f;
    f1C = 3;
    f2C = a;
    f14 = 1;
    f1E = 2;
    f0E = 1;
    f10 = 1;
    f12 = 1;
}
#endif
