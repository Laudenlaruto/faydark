// SkillCyclone::initRamps (unit main/SkillCyclone).
#include "skill.h"

#ifdef NONMATCHING
// 18/21 aligned, same size: the scheduler hoists the last `= 1` short store into the lwc1 latency slot, retail keeps source order.
extern const float D_00482880;
extern const float D_00482884;
extern const float D_00482888;
extern const float D_0048288C;

void SkillCyclone::initRamps()
{
    float a = D_00482880;
    float b = D_00482884;
    float c = D_00482888;
    float d = D_0048288C;
    f18 = 30;
    f34 = d;
    f24 = a;
    f28 = b;
    f1C = 40;
    f2C = c;
    f16 = 1;
    f20 = 24;
    f0E = 1;
    f10 = 1;
    f1A = 1;
    f12 = 1;
}
#endif
