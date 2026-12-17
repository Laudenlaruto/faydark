// SkillShieldBash::initRamps (unit main/SkillShieldBash).
#include "skill.h"

#ifdef NONMATCHING
// 23/26 aligned, same size: the scheduler hoists a short store into the lwc1 latency slot; retail keeps source order.
extern const float D_00483130;
extern const float D_00483134;
extern const float D_00483138;
extern const float D_0048313C;
extern const float D_00483140;

void SkillShieldBash::initRamps()
{
    float a = D_00483130;
    float b = D_00483134;
    float c = D_00483138;
    float d = D_0048313C;
    float e = D_00483140;
    f18 = 0x1E;
    f34 = e;
    f24 = a;
    f1A = 0x14;
    f28 = b;
    f1C = 4;
    f2C = c;
    f30 = d;
    f16 = 1;
    f20 = 0x1B;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f14 = 1;
    f1E = 1;
}
#endif
