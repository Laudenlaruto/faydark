// SkillColdWeapons::initRamps (unit main/SkillColdWeapons).
#include "skill.h"

#ifdef NONMATCHING
// 16/29 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482BE8;
extern const float D_00482BEC;

void SkillColdWeapons::initRamps()
{
    float a = D_00482BEC;
    float b = D_00482BE8;
    f4C = a;
    f18 = 0xE;
    f1A = 0xF;
    f28 = 2.0f;
    f1C = 0xC;
    f2C = 1.0f;
    f14 = 6;
    f1E = 0x19;
    f30 = b;
    f38 = 1;
    f42 = 2;
    f0E = 1;
    f24 = 2.0f;
    f10 = 1;
    f12 = 6;
}
#endif
