// SkillRangerCriticalHit::initRamps (unit main/SkillRangerCriticalHit).
#include "skill.h"

#ifdef NONMATCHING
// 21/24 aligned, same size: the scheduler hoists the f12 = 1 store into the lwc1 slot; retail keeps it last.
extern const float D_00483114;

void SkillRangerCriticalHit::initRamps()
{
    float a = D_00483114;
    f18 = 0xA;
    f24 = a;
    f10 = 5;
    f1A = 2;
    f28 = 0.5f;
    f1C = 0xF;
    f2C = 1.0f;
    f16 = 1;
    f20 = 0x24;
    f34 = 0;
    f0E = 1;
    f12 = 1;
}
#endif
