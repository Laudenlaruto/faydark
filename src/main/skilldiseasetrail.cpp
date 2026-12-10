// Unit main/SkillDiseaseTrail.
#include "skill.h"

#ifdef NONMATCHING
// 10/13 aligned, same size: registers and literal match; retail stores f18, f28, f24, f10, f1A, f0E (f28 = D_00482754 =
// 0.3330029846f, 2.0f loaded first); upstream only matches with volatile fields. Source order changes only move the
// stores around.
void SkillDiseaseTrail::initRamps()
{
    f18 = 10;
    f24 = 2.0f;
    f28 = 0.3330029846f;
    f10 = 1;
    f1A = 3;
    f0E = 1;
}
#endif
