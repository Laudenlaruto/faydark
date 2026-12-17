// SkillAncestralCall::initRamps (unit main/SkillAncestralCall).
#include "skill.h"
#include "rampview.h"

extern const float D_00482B1C;
extern const float D_00482B20;
extern const float D_00482B24;
extern const float D_00482B28;
extern const float D_00482B2C;

void SkillAncestralCall::initRamps()
{
    RampView *o = (RampView *)this;
    float a = D_00482B1C;
    float b = D_00482B20;
    float c = D_00482B24;
    float d = D_00482B28;
    float e = D_00482B2C;
    o->f18 = 0x7D;
    o->f34 = e;
    o->f24 = a;
    o->f1A = 0x6E;
    o->f28 = b;
    o->f1C = 0x14;
    o->f2C = c;
    o->f1E = 4;
    o->f30 = d;
    o->f16 = 1;
    o->f20 = 0x55;
    o->f0E = 1;
    o->f10 = 1;
    o->f12 = 1;
    o->f14 = 1;
}
