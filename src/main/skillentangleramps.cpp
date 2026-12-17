// SkillEntangle::initRamps (unit main/SkillEntangle).
#include "skill.h"
#include "rampview.h"

extern const float D_004830F8;
extern const float D_004830FC;
extern const float D_00483100;

void SkillEntangle::initRamps()
{
    RampView *o = (RampView *)this;
    float a = D_004830F8;
    float b = D_004830FC;
    float c = D_00483100;
    o->f1A = 5;
    o->f34 = c;
    o->f28 = a;
    o->f1C = 50;
    o->f2C = b;
    o->f16 = 1;
    o->f20 = 30;
    o->f0E = 1;
    o->f18 = 1;
    o->f24 = a;
    o->f10 = 1;
    o->f12 = 1;
}
