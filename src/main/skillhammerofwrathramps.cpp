// SkillHammerOfWrath::initRamps (unit main/SkillHammerOfWrath).
#include "skill.h"
#include "rampview.h"

void SkillHammerOfWrath::initRamps()
{
    RampView *p = (RampView *)this;
    float x = 2.0f, y = 2.5f;
    short one = 1;
    p->f2C = y;
    p->f18 = 40;
    p->f1A = 15;
    p->f28 = x;
    p->f12 = one;
    p->f1C = 5;
    p->f0E = one;
    p->f24 = x;
    p->f10 = one;
}
