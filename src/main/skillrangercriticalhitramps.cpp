// SkillRangerCriticalHit::initRamps (unit main/SkillRangerCriticalHit).
#include "skill.h"
#include "rampview.h"

extern const float D_00483114;

void SkillRangerCriticalHit::initRamps()
{
    RampView *o = (RampView *)this;
    float a = D_00483114;
    o->f18 = 10;
    o->f24 = a;
    o->f10 = 5;
    o->f1A = 2;
    o->f28 = 0.5f;
    o->f1C = 15;
    o->f2C = 1.0f;
    o->f16 = 1;
    o->f20 = 36;
    o->f34 = 0.0f;
    o->f0E = 1;
    o->f12 = 1;
}
