// SkillCriticalHit::initRamps (unit main/SkillCriticalHit).
#include "skill.h"

#ifdef NONMATCHING
// 19/22 aligned, same size: scheduler placement of the short stores differs from retail's source order (see skillbashramps.cpp).
extern const float D_00482C28;
extern const float D_00482C2C;
extern const float D_00482C30;
extern const float D_00482C34;

void SkillCriticalHit::initRamps()
{
    float a = D_00482C28;
    float b = D_00482C2C;
    float c = D_00482C30;
    float d = D_00482C34;
    f18 = 10;
    f34 = d;
    f24 = a;
    f1A = 6;
    f28 = b;
    f1C = 20;
    f2C = c;
    f16 = 1;
    f20 = 36;
    f0E = 1;
    f10 = 1;
    f12 = 1;
}
#endif
