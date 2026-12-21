// SkillRoot::initRamps (unit main/SkillRoot).
#include "skill.h"

#ifdef NONMATCHING
// 18/21 aligned, same size: the scheduler hoists a `= 1` short store, retail keeps source order.
extern const float D_00482C08;
extern const float D_00482C0C;
extern const float D_00482C10;
extern const float D_00482C14;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillRoot::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 1;
    rampRate[0] = 0.332983f;
    rampLevel[1] = 1;
    rampBase[1] = 5;
    rampRate[1] = 0.333f;
    rampLevel[2] = 1;
    rampBase[2] = 50;
    rampRate[2] = 2.000991f;
    rampLevel[4] = 1;
    rampBase[4] = 88;
    rampRate[4] = 4.000011f;
}
