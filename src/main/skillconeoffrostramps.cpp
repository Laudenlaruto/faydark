// SkillConeOfFrost::initRamps (unit main/SkillConeOfFrost).
#include "skill.h"
#include "rampview.h"

extern const float D_00482CBC;
extern const float D_00482CC0;
extern const float D_00482CC4;
extern const float D_00482CC8;

void SkillConeOfFrost::initRamps()
{
    RampView *p = (RampView *)this;
    float a = D_00482CBC;
    float b = D_00482CC0;
    float c = D_00482CC4;
    float d = D_00482CC8;
    p->f18 = 225;
    p->f34 = d;
    p->f24 = a;
    p->f28 = b;
    p->f1C = 20;
    p->f2C = c;
    p->f16 = 1;
    p->f20 = 36;
    p->f0E = 1;
    p->f10 = 1;
    p->f1A = 1;
    p->f12 = 1;
}
