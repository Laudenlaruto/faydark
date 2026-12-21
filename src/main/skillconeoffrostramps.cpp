// SkillConeOfFrost::initRamps (unit main/SkillConeOfFrost).
#include "skill.h"

#ifdef NONMATCHING
// 18/21 aligned, same size: the scheduler hoists the last `= 1` short store, retail keeps source order.
extern const float D_00482CBC;
extern const float D_00482CC0;
extern const float D_00482CC4;
extern const float D_00482CC8;

#endif

// Sets the per-rank ramps, ramp by ramp.
void SkillConeOfFrost::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 225;
    rampRate[0] = 5.000945f;
    rampLevel[1] = 1;
    rampBase[1] = 1;
    rampRate[1] = 3.999971f;
    rampLevel[2] = 1;
    rampBase[2] = 20;
    rampRate[2] = 1.000954f;
    rampLevel[4] = 1;
    rampBase[4] = 36;
    rampRate[4] = 3.000977f;
}
