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

// 5/25: constant-1 stores and the 5/4 immediates are scheduled differently; permuter needs dummy locals.
void SkillHarmTouch::initRamps()
{
    f18 = 420;
    f24 = 11.999881f;
    f28 = 0.333f;
    f20 = 210;
    f34 = 7.999801f;
    f42 = 5;
    f4C = 5.000006f;
    f3A = 1;
    f44 = 4;
    f50 = 0.0f;
    f10 = (f0E = 1);
    f1A = 5;
    f16 = 1;
    f38 = 1;
}
#endif
