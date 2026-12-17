// SkillSummonSkeleton::initRamps (unit main/SkillSummonSkeleton).
#include "skill.h"

#ifdef NONMATCHING
// 12/14 aligned, same size: the scheduler hoists the last `= 1` short store, retail keeps source order.
void SkillSummonSkeleton::initRamps()
{
    float one = 1.0f;
    float five = 5.0f;
    f18 = 13;
    f28 = five;
    f24 = one;
    f10 = 1;
    f1A = 5;
    f0E = 1;
}
#endif
