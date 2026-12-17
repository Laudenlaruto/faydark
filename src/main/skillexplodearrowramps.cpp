// SkillExplodeArrow::initRamps (unit main/ExplodeArrowProjectile).
#include "skill.h"

#ifdef NONMATCHING
// 22/41 aligned, same size: float registers and the position of some short stores differ from retail.
extern const float D_00482A18;
extern const float D_00482A1C;
extern const float D_00482A20;
extern const float D_00482A24;

void SkillExplodeArrow::initRamps()
{
    float a = D_00482A18;
    float b = D_00482A1C;
    float c = D_00482A20;
    float d = D_00482A24;
    f54 = 1.0f;
    f18 = 125;
    f24 = a;
    f1A = 417;
    f28 = b;
    f12 = 5;
    f1C = 50;
    f2C = c;
    f20 = 68;
    f34 = d;
    f42 = 2;
    f4C = 2.0f;
    f44 = 400;
    f50 = 5.0f;
    f3C = 1;
    f46 = 45;
    f0E = 1;
    f10 = 1;
    f16 = 1;
    f38 = 1;
    f3A = 1;
}
#endif
