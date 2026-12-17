// SkillEntangle::initRamps (unit main/SkillEntangle).
#include "skill.h"

#ifdef NONMATCHING
// 13/20 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_004830F8;
extern const float D_004830FC;
extern const float D_00483100;

void SkillEntangle::initRamps()
{
    float a = D_00483100;
    float b = D_004830F8;
    float c = D_004830FC;
    f1A = 5;
    f34 = a;
    f28 = b;
    f1C = 0x32;
    f2C = c;
    f16 = 1;
    f20 = 0x1E;
    f0E = 1;
    f18 = 1;
    f24 = b;
    f10 = 1;
    f12 = 1;
}
#endif
