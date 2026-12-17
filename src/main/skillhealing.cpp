// SkillHealing (main/SkillHealing).
#include "skill.h"

#ifdef NONMATCHING
// NONMATCHING: 7/21 aligned, same size 0x54; the scheduler moves the halfword stores and allocates the float constants
// ($f1..$f3) differently from retail; the permuter did not reach 0.
void SkillHealing::initRamps()
{
    f24 = 5.000057f;
    f34 = 9.999557f;
    f28 = 0.499957f;
    f12 = 5;
    f1C = 15;
    f2C = 4.999977f;
    f16 = 1;
    f20 = 88;
    f0E = 1;
    f18 = 15;
    f10 = 5;
    f1A = 5;
}
#endif
