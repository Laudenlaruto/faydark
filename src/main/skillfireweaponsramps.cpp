// SkillFireWeapons::initRamps (unit main/SkillFireWeapons).
#include "skill.h"

#ifdef NONMATCHING
// 9/28 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482BB0;
extern const float D_00482BB4;

void SkillFireWeapons::initRamps()
{
    float a = D_00482BB4;
    float b = D_00482BB0;
    f4C = a;
    f18 = 0x15;
    f28 = 2.0f;
    f1C = 2;
    f2C = b;
    f14 = 6;
    f1E = 0xF;
    f30 = 1.0f;
    f38 = 1;
    f42 = 4;
    f0E = 1;
    f24 = 2.0f;
    f10 = 1;
    f1A = 0xF;
    f12 = 6;
}
#endif
