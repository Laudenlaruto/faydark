// SkillShockOfFrost::initRamps (unit main/SkillShockOfFrost).
#include "skill.h"

#ifdef NONMATCHING
// 15/35 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482F8C;
extern const float D_00482F90;
extern const float D_00482F94;

void SkillShockOfFrost::initRamps()
{
    float a = D_00482F8C;
    float b = D_00482F90;
    float c = D_00482F94;
    f18 = 0x1E;
    f54 = 2.0f;
    f24 = a;
    f28 = 0.25f;
    f12 = 5;
    f1C = 0x1B;
    f2C = 4.0f;
    f42 = 3;
    f4C = b;
    f44 = 1;
    f50 = c;
    f3C = 0xA;
    f46 = 0xE;
    f0E = 1;
    f10 = 5;
    f1A = 3;
    f38 = 1;
    f3A = 0xA;
}
#endif
