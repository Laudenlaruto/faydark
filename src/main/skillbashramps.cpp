// SkillBash::initRamps (unit main/SkillBash), on its own: skillbash.cpp includes player.h, which conflicts with skill.h.
#include "skill.h"

#ifdef NONMATCHING
// 25/27 aligned, same size: the scheduler hoists one `= 1` short store into the lwc1 latency slot, retail keeps source order.
extern const float D_00482AB8;
extern const float D_00482ABC;
extern const float D_00482AC0;
extern const float D_00482AC4;

void SkillBash::initRamps()
{
    float a = D_00482AB8;
    float b = D_00482ABC;
    float c = D_00482AC0;
    float q = 0.25f;
    float d = D_00482AC4;
    f18 = 50;
    f34 = d;
    f24 = a;
    f1A = 20;
    f28 = b;
    f1C = 4;
    f2C = c;
    f30 = q;
    f16 = 1;
    f20 = 16;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f1E = 1;
    f14 = 1;
}
#endif
