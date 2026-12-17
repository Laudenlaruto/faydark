// Unit main/SkillDiseaseTrail.
#include "skill.h"

// The fields are written through a volatile view: retail's store order (f18, f28, f24, f10, f1A, f0E) survives only that way.
struct RampView {
    char pad0[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C;
    char pad1[6];
    volatile float f24, f28, f2C;
};

void SkillDiseaseTrail::initRamps()
{
    RampView *a = (RampView *)this;
    float x = 2.0f;
    a->f18 = 10;
    a->f28 = 0.33299999f;
    a->f24 = x;
    a->f10 = 1;
    a->f1A = 3;
    a->f0E = 1;
}
