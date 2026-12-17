// SkillConeOfFire::initRamps (unit main/SkillConeOfFire).
#include "skill.h"
#include "rampview.h"

extern const float D_00482E3C;
extern const float D_00482E40;

void SkillConeOfFire::initRamps()
{
    RampView *p = (RampView *)this;
    float a = 5.0f, b = D_00482E3C, c = 2.0f, d = D_00482E40;
    p->f18 = 275;
    p->f50 = d;
    p->f24 = a;
    p->f28 = b;
    p->f42 = 2;
    p->f4C = c;
    p->f3A = 1;
    p->f44 = 30;
    p->f0E = 1;
    p->f10 = 1;
    p->f1A = 30;
    p->f38 = 1;
}
