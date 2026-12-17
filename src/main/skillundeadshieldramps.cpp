// Unit main/SkillUndeadShield (the skill's per-rank ramps; its spells are in skillundeadshield.cpp).
#include "skill.h"

extern const float D_00482CF0;

#ifdef NONMATCHING
// 11/19 aligned, same size: constants load into retail's registers (f2 = D_00482CF0, f1 = 5.0, f0 = 3.0) but the
// scheduler interleaves the loads and the stores differently (retail stores 0x18 first and 0x10 last).
// Sets the per-rank ramps: base values and the rate each rank adds.
void SkillUndeadShield::initRamps()
{
    f28 = D_00482CF0;
    f24 = 5.0f;
    f2C = 3.0f;
    f12 = 1;
    f18 = 5;
    f1A = 0xA;
    f1C = 3;
    f0E = 1;
    f10 = 1;
}
#endif
