// SkillClericRoot::initRamps (unit main/SkillClericRoot).
#include "skill.h"

#ifdef NONMATCHING
// 14/19 aligned, same size: the scheduler moves some short stores into the lwc1 latency slots, retail keeps source order.
extern const float D_004830D8;
extern const float D_004830DC;

void SkillClericRoot::initRamps()
{
    float a = D_004830D8;
    float b = D_004830DC;
    f1A = 5;
    f28 = a;
    f1C = 50;
    f2C = b;
    f16 = 1;
    f20 = 55;
    f34 = 0;
    f0E = 1;
    f18 = 1;
    f24 = a;
    f10 = 1;
    f12 = 1;
}
#endif
