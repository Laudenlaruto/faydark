// SkillFireWeapons::initRamps (unit main/SkillFireWeapons).
#include "skill.h"
#include "rampview.h"

extern const float D_00482BB0;
extern const float D_00482BB4;

void SkillFireWeapons::initRamps()
{
    RampView *o = (RampView *)this;
    short one = 1, fif = 15, six = 6;
    float a = 2.0f, b = D_00482BB0, c = 1.0f, d = D_00482BB4;
    o->f4C = d;
    o->f18 = 21;
    o->f28 = a;
    o->f1C = 2;
    o->f2C = b;
    o->f14 = six;
    o->f1E = fif;
    o->f30 = c;
    o->f38 = one;
    o->f42 = 4;
    o->f0E = one;
    o->f24 = a;
    o->f10 = one;
    o->f1A = fif;
    o->f12 = six;
}
