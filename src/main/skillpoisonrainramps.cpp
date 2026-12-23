// SkillPoisonRain::initRamps (unit main/SkillPoisonRain).
#include "skill.h"

#ifdef NONMATCHING
// 14/26 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482FF8;
extern const float D_00482FFC;

#endif

// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillPoisonRain::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 0;
    rampRate[0] = 0;
    rampLevel[1] = 1;
    rampBase[1] = 0;
    rampRate[1] = 0;
    rampLevel[2] = 1;
    rampBase[2] = 0;
    rampRate[2] = 0;
    rampLevel2[0] = 1;
    rampBase2[0] = 2;
    rampRate2[0] = 2.0f;
    rampLevel2[1] = 1;
    rampBase2[1] = 2;
    rampRate2[1] = 0.1f;
    rampLevel2[2] = 1;
    rampBase2[2] = 3;
    rampRate2[2] = 0.05f;
}
