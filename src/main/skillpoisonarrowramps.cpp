// SkillPoisonArrow::initRamps (unit main/SkillPoisonArrow).
#include "skill.h"

#ifdef NONMATCHING
// 28/31 aligned, same size: the scheduler hoists a `= 1` short store, retail keeps source order.
extern const float D_004829B4;
extern const float D_004829B8;
extern const float D_004829BC;
extern const float D_004829C0;
extern const float D_004829C4;
extern const float D_004829C8;

void SkillPoisonArrow::initRamps()
{
    float a = D_004829B4;
    float b = D_004829B8;
    float c = D_004829BC;
    float d = D_004829C0;
    float e = D_004829C4;
    float f = D_004829C8;
    f18 = 40;
    f4C = f;
    f24 = a;
    f1A = 366;
    f28 = b;
    f2C = c;
    f1E = 3;
    f30 = d;
    f20 = 37;
    f34 = e;
    f38 = 1;
    f42 = 2;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f1C = 1;
    f14 = 1;
    f16 = 1;
}
#endif
