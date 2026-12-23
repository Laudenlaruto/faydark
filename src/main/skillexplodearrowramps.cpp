// SkillExplodeArrow::initRamps (unit main/ExplodeArrowProjectile).
#include "skill.h"

#ifdef NONMATCHING
// 22/41 aligned, same size: float registers and the position of some short stores differ from retail.
extern const float D_00482A18;
extern const float D_00482A1C;
extern const float D_00482A20;
extern const float D_00482A24;

#endif

// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillExplodeArrow::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 125;
    rampRate[0] = 4.999991f;
    rampLevel[1] = 1;
    rampBase[1] = 417;
    rampRate[1] = 12.846883f;
    rampLevel[2] = 5;
    rampBase[2] = 50;
    rampRate[2] = 2.999819f;
    rampLevel[4] = 1;
    rampBase[4] = 68;
    rampRate[4] = 2.999967f;
    rampLevel2[0] = 1;
    rampBase2[0] = 2;
    rampRate2[0] = 2.0f;
    rampLevel2[1] = 1;
    rampBase2[1] = 400;
    rampRate2[1] = 5.0f;
    rampLevel2[2] = 1;
    rampBase2[2] = 45;
    rampRate2[2] = 1.0f;
}
