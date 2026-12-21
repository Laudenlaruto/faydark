// SkillBash::initRamps (unit main/SkillBash), on its own: skillbash.cpp includes player.h, which conflicts with skill.h.
#include "skill.h"

#ifdef NONMATCHING
// 25/27 aligned, same size: the scheduler hoists one `= 1` short store into the lwc1 latency slot, retail keeps source order.
extern const float D_00482AB8;
extern const float D_00482ABC;
extern const float D_00482AC0;
extern const float D_00482AC4;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillBash::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 50;
    rampRate[0] = 9.999928f;
    rampLevel[1] = 1;
    rampBase[1] = 20;
    rampRate[1] = 1.999972f;
    rampLevel[2] = 1;
    rampBase[2] = 4;
    rampRate[2] = 0.500002f;
    rampLevel[3] = 1;
    rampBase[3] = 1;
    rampRate[3] = 0.25f;
    rampLevel[4] = 1;
    rampBase[4] = 16;
    rampRate[4] = 2.999984f;
}
