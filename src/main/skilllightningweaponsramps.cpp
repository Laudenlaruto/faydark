// SkillLightningWeapons::initRamps (unit main/SkillLightningWeapons).
#include "skill.h"

#ifdef NONMATCHING
// 12/28 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482B70;
extern const float D_00482B74;

void SkillLightningWeapons::initRamps()
{
    float a = D_00482B74;
    float b = D_00482B70;
    f4C = a;
    f1A = 0xF;
    f28 = 2.0f;
    f1C = 8;
    f2C = 1.0f;
    f14 = 6;
    f1E = 0x15;
    f30 = b;
    f38 = 1;
    f42 = 2;
    f0E = 1;
    f18 = 6;
    f24 = 2.0f;
    f10 = 1;
    f12 = 6;
}
#endif
