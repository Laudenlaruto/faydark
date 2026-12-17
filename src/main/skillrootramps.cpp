// SkillRoot::initRamps (unit main/SkillRoot).
#include "skill.h"
#include "rampview.h"

extern const float D_00482C08;
extern const float D_00482C0C;
extern const float D_00482C10;
extern const float D_00482C14;

void SkillRoot::initRamps()
{
    RampView *p = (RampView *)this;
    float a = D_00482C08;
    float b = D_00482C0C;
    float c = D_00482C10;
    float d = D_00482C14;
    p->f24 = a;
    p->f34 = d;
    p->f1A = 5;
    p->f28 = b;
    p->f1C = 50;
    p->f2C = c;
    p->f16 = 1;
    p->f20 = 88;
    p->f0E = 1;
    p->f18 = 1;
    p->f10 = 1;
    p->f12 = 1;
}
