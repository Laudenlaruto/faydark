// SkillLightningWeapons::initRamps (unit main/SkillLightningWeapons).
#include "skill.h"
#include "rampview.h"

extern const float D_00482B70;
extern const float D_00482B74;

void SkillLightningWeapons::initRamps()
{
    RampView *o = (RampView *)this;
    short one = 1, six = 6;
    float a = 2.0f, b = 1.0f, c = D_00482B70, d = D_00482B74;
    o->f4C = d;
    o->f1A = 15;
    o->f28 = a;
    o->f1C = 8;
    o->f2C = b;
    o->f14 = six;
    o->f1E = 21;
    o->f30 = c;
    o->f38 = one;
    o->f42 = 2;
    o->f0E = one;
    o->f18 = six;
    o->f24 = a;
    o->f10 = one;
    o->f12 = six;
}
