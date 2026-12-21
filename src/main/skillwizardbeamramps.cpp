// SkillWizardBeam::initRamps (unit main/SkillWizardBeam).
#include "skill.h"

#ifdef NONMATCHING
// 15/22 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482EC0;
extern const float D_00482EC4;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillWizardBeam::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 38;
    rampRate[0] = 2.0f;
    rampLevel[1] = 1;
    rampBase[1] = 6;
    rampRate[1] = 0.333f;
    rampLevel[2] = 5;
    rampBase[2] = 1;
    rampRate[2] = 0.333f;
    rampLevel[3] = 5;
    rampBase[3] = 4;
    rampRate[3] = 0.2f;
}
