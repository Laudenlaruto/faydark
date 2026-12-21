// SkillCriticalHit::initRamps (unit main/SkillCriticalHit).
#include "skill.h"

#ifdef NONMATCHING
// 19/22 aligned, same size: scheduler placement of the short stores differs from retail's source order (see skillbashramps.cpp).
extern const float D_00482C28;
extern const float D_00482C2C;
extern const float D_00482C30;
extern const float D_00482C34;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillCriticalHit::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 10;
    rampRate[0] = 2.999985f;
    rampLevel[1] = 1;
    rampBase[1] = 6;
    rampRate[1] = 1.000993f;
    rampLevel[2] = 1;
    rampBase[2] = 20;
    rampRate[2] = 0.999986f;
    rampLevel[4] = 1;
    rampBase[4] = 36;
    rampRate[4] = 3.999994f;
}
