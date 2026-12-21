// SkillCyclone::initRamps (unit main/SkillCyclone).
#include "skill.h"

#ifdef NONMATCHING
// 18/21 aligned, same size: the scheduler hoists the last `= 1` short store into the lwc1 latency slot, retail keeps source order.
extern const float D_00482880;
extern const float D_00482884;
extern const float D_00482888;
extern const float D_0048288C;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillCyclone::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 30;
    rampRate[0] = 2.999993f;
    rampLevel[1] = 1;
    rampBase[1] = 1;
    rampRate[1] = 0.2f;
    rampLevel[2] = 1;
    rampBase[2] = 40;
    rampRate[2] = 1.999967f;
    rampLevel[4] = 1;
    rampBase[4] = 24;
    rampRate[4] = 2.999901f;
}
