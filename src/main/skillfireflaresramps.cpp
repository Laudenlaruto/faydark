// SkillFireFlares::initRamps (unit main/SkillFireFlares).
#include "skill.h"
#include "rampview.h"

extern const float D_00482A84;
extern const float D_00482A88;
extern const float D_00482A8C;
extern const float D_00482A90;

void SkillFireFlares::initRamps()
{
    RampView *p = (RampView *)this;
    float a = D_00482A84;
    float b = D_00482A88;
    float c = D_00482A8C;
    float d = D_00482A90;
    p->f18 = 86;
    p->f30 = d;
    p->f24 = a;
    p->f10 = 7;
    p->f1A = 32;
    p->f28 = b;
    p->f1C = 8;
    p->f2C = c;
    p->f1E = 1;
    p->f0E = 1;
    p->f12 = 1;
    p->f14 = 1;
}
