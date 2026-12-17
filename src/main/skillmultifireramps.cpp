// SkillMultiFire::initRamps (unit main/SkillMultiFire).
#include "skill.h"

#ifdef NONMATCHING
// 31/37 aligned, same size: the scheduler moves some short stores relative to the lwc1 latency slots.
extern const float D_004829F0;
extern const float D_004829F4;
extern const float D_004829F8;
extern const float D_004829FC;
extern const float D_00482A00;

void SkillMultiFire::initRamps()
{
    float a = D_004829F0;
    float b = D_004829F4;
    float c = D_004829F8;
    float d = D_004829FC;
    float e = D_00482A00;
    f18 = 120;
    f54 = e;
    f24 = a;
    f1A = 478;
    f28 = b;
    f2C = c;
    f20 = 5;
    f34 = d;
    f4C = 2.0f;
    f44 = 450;
    f50 = 4.0f;
    f3C = 1;
    f46 = 2;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f1C = 2;
    f16 = 1;
    f38 = 1;
    f42 = 2;
    f3A = 1;
}
#endif
