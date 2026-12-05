// SkillHarmTouch (main/SkillHarmTouch).
#include "skill.h"
#include "vec.h"

extern const char D_00477FD0[];
extern const float D_004828A8;
extern const float D_004828AC;
extern const float D_004828B0;
extern const float D_004828B4;

#ifdef NONMATCHING
// Drafts (add `SkillHarmTouch(); void initRamps();` to the class in skill.h once they match).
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
    f24 = D_004828A8;
    f28 = D_004828AC;
    f20 = 210;
    f34 = D_004828B0;
    f42 = 5;
    f4C = D_004828B4;
    f3A = 1;
    f44 = 4;
    f50 = 0.0f;
    f10 = (f0E = 1);
    f1A = 5;
    f16 = 1;
    f38 = 1;
}
#endif
