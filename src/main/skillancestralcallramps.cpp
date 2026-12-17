// SkillAncestralCall::initRamps (unit main/SkillAncestralCall).
#include "skill.h"

#ifdef NONMATCHING
// 14/27 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482B1C;
extern const float D_00482B20;
extern const float D_00482B24;
extern const float D_00482B28;
extern const float D_00482B2C;

void SkillAncestralCall::initRamps()
{
    float a = D_00482B2C;
    float b = D_00482B1C;
    float c = D_00482B20;
    float d = D_00482B24;
    float e = D_00482B28;
    f18 = 0x7D;
    f34 = a;
    f24 = b;
    f1A = 0x6E;
    f28 = c;
    f1C = 0x14;
    f2C = d;
    f1E = 4;
    f30 = e;
    f16 = 1;
    f20 = 0x55;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f14 = 1;
}
#endif
