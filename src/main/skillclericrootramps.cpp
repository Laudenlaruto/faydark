// SkillClericRoot::initRamps (unit main/SkillClericRoot).
#include "skill.h"

#ifdef NONMATCHING
// 14/19 aligned, same size: the scheduler moves some short stores into the lwc1 latency slots, retail keeps source order.
extern const float D_004830D8;
extern const float D_004830DC;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillClericRoot::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 1;
    rampRate[0] = 0.333f;
    rampLevel[1] = 1;
    rampBase[1] = 5;
    rampRate[1] = 0.333f;
    rampLevel[2] = 1;
    rampBase[2] = 50;
    rampRate[2] = 2.000003f;
    rampLevel[4] = 1;
    rampBase[4] = 55;
    rampRate[4] = 0;
}
