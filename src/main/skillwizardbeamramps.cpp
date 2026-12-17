// SkillWizardBeam::initRamps (unit main/SkillWizardBeam).
#include "skill.h"
#include "rampview.h"

extern const float D_00482EC0;
extern const float D_00482EC4;

void SkillWizardBeam::initRamps()
{
    RampView *o = (RampView *)this;
    float a = D_00482EC0;
    float c = 2.0f;
    float b = D_00482EC4;
    short one = 1;
    short five = 5;
    o->f30 = b;
    o->f18 = 38;
    o->f24 = c;
    o->f1A = 6;
    o->f1C = one;
    o->f2C = a;
    o->f14 = five;
    o->f1E = 4;
    o->f0E = one;
    o->f10 = one;
    o->f28 = a;
    o->f12 = five;
}
