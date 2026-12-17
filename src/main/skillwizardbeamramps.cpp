// SkillWizardBeam::initRamps (unit main/SkillWizardBeam).
#include "skill.h"

#ifdef NONMATCHING
// 15/22 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482EC0;
extern const float D_00482EC4;

void SkillWizardBeam::initRamps()
{
    float a = D_00482EC0;
    float b = D_00482EC4;
    f30 = b;
    f18 = 38;
    f24 = 2.0f;
    f1A = 6;
    f1C = 1;
    f2C = a;
    f14 = 5;
    f1E = 4;
    f0E = 1;
    f10 = 1;
    f28 = a;
    f12 = 5;
}
#endif
