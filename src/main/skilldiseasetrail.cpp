// Unit main/SkillDiseaseTrail.
#include "skill.h"

#ifdef NONMATCHING
// 11/13 aligned, same size: registers and literal match; retail stores f0E, f18, f24, f28, f1A, f10 (f28 = D_00482754 =
// 0.3330029846f, 2.0f loaded first); upstream only matches with volatile fields. Source order changes only move the
// stores around; this order is the best found.
void SkillDiseaseTrail::initRamps()
{
    f0E = 1;
    f18 = 10;
    f24 = 2.0f;
    f28 = 0.3330029846f;
    f1A = 3;
    f10 = 1;
}
#endif
