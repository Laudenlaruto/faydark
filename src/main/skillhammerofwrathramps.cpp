// SkillHammerOfWrath::initRamps (unit main/SkillHammerOfWrath).
#include "skill.h"

#ifdef NONMATCHING
// 14/18 aligned, same size: the scheduler hoists `= 1` short stores into the lwc1 latency slots, retail keeps source order.
void SkillHammerOfWrath::initRamps()
{
    f2C = 2.5f;
    f18 = 40;
    f1A = 15;
    f28 = 2.0f;
    f12 = 1;
    f1C = 5;
    f0E = 1;
    f24 = 2.0f;
    f10 = 1;
}
#endif
