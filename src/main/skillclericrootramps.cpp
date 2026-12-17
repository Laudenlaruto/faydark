// SkillClericRoot::initRamps (unit main/SkillClericRoot).
#include "skill.h"
#include "rampview.h"

extern const float D_004830D8;
extern const float D_004830DC;

void SkillClericRoot::initRamps()
{
    RampView *o = (RampView *)this;
    float a = D_004830D8;
    float b = D_004830DC;
    o->f1A = 5;
    o->f28 = a;
    o->f1C = 50;
    o->f2C = b;
    o->f16 = 1;
    o->f20 = 55;
    o->f34 = 0.0f;
    o->f0E = 1;
    o->f18 = 1;
    o->f24 = a;
    o->f10 = 1;
    o->f12 = 1;
}
