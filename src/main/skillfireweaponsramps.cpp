// SkillFireWeapons::initRamps (unit main/SkillFireWeapons).
#include "skill.h"

#ifdef NONMATCHING
// 9/28 aligned, same size: float registers and the position of the short stores differ from retail.
extern const float D_00482BB0;
extern const float D_00482BB4;

#endif

// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillFireWeapons::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 0x15;
    rampRate[0] = 2.0f;
    rampLevel[1] = 1;
    rampBase[1] = 0xF;
    rampRate[1] = 2.0f;
    rampLevel[2] = 6;
    rampBase[2] = 2;
    rampRate[2] = 0.333f;
    rampLevel[3] = 6;
    rampBase[3] = 0xF;
    rampRate[3] = 1.0f;
    rampLevel2[0] = 1;
    rampBase2[0] = 4;
    rampRate2[0] = 2.000019f;
}
