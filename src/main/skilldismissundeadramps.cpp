// SkillDismissUndead::initRamps (unit main/SkillDismissUndead).
#include "skill.h"
#include "rampview.h"

void SkillDismissUndead::initRamps()
{
    RampView *a = (RampView *)this;
    float x = 7.0f;
    float y = 0.25f;
    short one = 1;
    a->f2C = y;
    a->f18 = 250;
    a->f1A = 50;
    a->f28 = x;
    a->f12 = one;
    a->f1C = 3;
    a->f0E = one;
    a->f24 = x;
    a->f10 = one;
}
