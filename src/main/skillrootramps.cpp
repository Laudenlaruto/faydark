// SkillRoot::initRamps (unit main/SkillRoot).
#include "skill.h"

#ifdef NONMATCHING
// 18/21 aligned, same size: the scheduler hoists a `= 1` short store, retail keeps source order.
extern const float D_00482C08;
extern const float D_00482C0C;
extern const float D_00482C10;
extern const float D_00482C14;

void SkillRoot::initRamps()
{
    float a = D_00482C08;
    float b = D_00482C0C;
    float c = D_00482C10;
    float d = D_00482C14;
    f24 = a;
    f34 = d;
    f1A = 5;
    f28 = b;
    f1C = 50;
    f2C = c;
    f16 = 1;
    f20 = 88;
    f0E = 1;
    f18 = 1;
    f10 = 1;
    f12 = 1;
}
#endif
