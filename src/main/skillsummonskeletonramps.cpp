// SkillSummonSkeleton::initRamps (unit main/SkillSummonSkeleton).
#include "skill.h"
#include "rampview.h"

void SkillSummonSkeleton::initRamps()
{
    RampView *a = (RampView *)this;
    float one = 1.0f;
    float five = 5.0f;
    a->f18 = 13;
    a->f28 = five;
    a->f24 = one;
    a->f10 = 1;
    a->f1A = 5;
    a->f0E = 1;
}
