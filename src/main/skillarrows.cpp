// Unit main/SkillFireArrow (and the cold arrow beside it).
#include "skill.h"

#ifdef NONMATCHING
// Draft: same instructions as retail but scheduled differently (retail loads
// all float literals first, builds 2.0f after them).
// Sets the per-rank ramps: base values and the rate each rank adds.
void SkillFireArrow::initRamps()
{
    f18 = 0x1F;
    f4C = 2.0f;
    f24 = 5.000854970f;
    f1A = 0x18B;
    f28 = 22.43477059f;
    f1C = 8;
    f2C = 0.4149989785f;
    f20 = 0x19;
    f34 = 2.999980928f;
    f38 = 1;
    f42 = 2;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f16 = 1;
}

void SkillColdArrow::initRamps()
{
    f18 = 0x28;
    f4C = 2.0f;
    f24 = 5.000841619f;
    f1A = 0x1F2;
    f28 = 5.604514600f;
    f1C = 6;
    f2C = 4.999978543f;
    f1E = 3;
    f30 = 0.3320029975f;
    f20 = 0xE;
    f34 = 2.999969960f;
    f38 = 1;
    f42 = 2;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f14 = 1;
    f16 = 1;
}
#endif
