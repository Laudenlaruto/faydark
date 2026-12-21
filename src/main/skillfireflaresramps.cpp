// SkillFireFlares::initRamps (unit main/SkillFireFlares).
#include "skill.h"

#ifdef NONMATCHING
// 20/22 aligned, same size: the scheduler hoists a `= 1` short store, retail keeps source order.
extern const float D_00482A84;
extern const float D_00482A88;
extern const float D_00482A8C;
extern const float D_00482A90;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillFireFlares::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 86;
    rampRate[0] = 3.99999f;
    rampLevel[1] = 7;
    rampBase[1] = 32;
    rampRate[1] = 0.999999f;
    rampLevel[2] = 1;
    rampBase[2] = 8;
    rampRate[2] = 0.999994f;
    rampLevel[3] = 1;
    rampBase[3] = 1;
    rampRate[3] = 0.333f;
}
