// SkillShieldBash::initRamps (unit main/SkillShieldBash).
#include "skill.h"
#include "rampview.h"

extern const float D_00483130;
extern const float D_00483134;
extern const float D_00483138;
extern const float D_0048313C;
extern const float D_00483140;

void SkillShieldBash::initRamps()
{
    RampView *o = (RampView *)this;
    float a = D_00483130;
    float b = D_00483134;
    float c = D_00483138;
    float d = D_0048313C;
    float e = D_00483140;
    o->f18 = 30;
    o->f34 = e;
    o->f24 = a;
    o->f1A = 20;
    o->f28 = b;
    o->f1C = 4;
    o->f2C = c;
    o->f30 = d;
    o->f16 = 1;
    o->f20 = 27;
    o->f0E = 1;
    o->f10 = 1;
    o->f12 = 1;
    o->f14 = 1;
    o->f1E = 1;
}
