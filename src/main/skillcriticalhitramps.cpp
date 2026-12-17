// SkillCriticalHit::initRamps (unit main/SkillCriticalHit).
#include "skill.h"
#include "rampview.h"

extern const float D_00482C28;
extern const float D_00482C2C;
extern const float D_00482C30;
extern const float D_00482C34;

void SkillCriticalHit::initRamps()
{
    RampView *p = (RampView *)this;
    float a = D_00482C28;
    float b = D_00482C2C;
    float c = D_00482C30;
    float d = D_00482C34;
    p->f18 = 10;
    p->f34 = d;
    p->f24 = a;
    p->f1A = 6;
    p->f28 = b;
    p->f1C = 20;
    p->f2C = c;
    p->f16 = 1;
    p->f20 = 36;
    p->f0E = 1;
    p->f10 = 1;
    p->f12 = 1;
}
