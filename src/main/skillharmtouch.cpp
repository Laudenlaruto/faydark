// SkillHarmTouch (main/SkillHarmTouch).
#include "skill.h"
#include "vec.h"

extern const char D_00477FD0[];

#ifdef NONMATCHING
// Drafts (declared under NONMATCHING in skill.h).
// ctor 10/12: only the order of `li a1,300` / `li a2,7` differs; the permuter only gets there with a dummy local.
SkillHarmTouch::SkillHarmTouch()
{
    f0C = 300;
    name = D_00477FD0;
    f08 = 7;
    f04 = 0;
}

#endif

// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillHarmTouch::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 420;
    rampRate[0] = 11.999881f;
    rampLevel[1] = 1;
    rampBase[1] = 5;
    rampRate[1] = 0.333f;
    rampLevel[4] = 1;
    rampBase[4] = 210;
    rampRate[4] = 7.999801f;
    rampLevel2[0] = 1;
    rampBase2[0] = 5;
    rampRate2[0] = 5.000006f;
    rampLevel2[1] = 1;
    rampBase2[1] = 4;
    rampRate2[1] = 0.0f;
}
