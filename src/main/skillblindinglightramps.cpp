// SkillBlindingLight::initRamps (unit main/SkillBlindingLight).
#include "skill.h"
#include "rampview.h"

extern const float D_00482EE8;

void SkillBlindingLight::initRamps()
{
    RampView *a = (RampView *)this;
    float two = 2.0f;
    float three = 3.0f;
    float g = D_00482EE8;
    float q = 0.25f;
    short one = 1;
    a->f18 = 50;
    a->f30 = q;
    a->f24 = two;
    a->f1A = 35;
    a->f28 = three;
    a->f1C = 3;
    a->f2C = g;
    a->f14 = one;
    a->f1E = 2;
    a->f0E = one;
    a->f10 = one;
    a->f12 = one;
}
