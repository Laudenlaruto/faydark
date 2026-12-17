// SkillDismissUndead::initRamps (unit main/SkillDismissUndead).
#include "skill.h"

#ifdef NONMATCHING
// 14/18 aligned, same size: the scheduler hoists `= 1` short stores into the lwc1 latency slots, retail keeps source order.
void SkillDismissUndead::initRamps()
{
    f2C = 0.25f;
    f18 = 250;
    f1A = 50;
    f28 = 7.0f;
    f12 = 1;
    f1C = 3;
    f0E = 1;
    f24 = 7.0f;
    f10 = 1;
}
#endif
