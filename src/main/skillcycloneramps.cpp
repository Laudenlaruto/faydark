// SkillCyclone::initRamps (unit main/SkillCyclone).
#include "skill.h"

extern const float D_00482880;
extern const float D_00482884;
extern const float D_00482888;
extern const float D_0048288C;

// The fields are written through a volatile view: retail's store order survives only that way.
struct CycloneRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
};

void SkillCyclone::initRamps()
{
    CycloneRampView *a = (CycloneRampView *)this;
    float g1 = D_00482880, g2 = D_00482884, g3 = D_00482888, g4 = D_0048288C;
    a->f18 = 30;
    a->f34 = g4;
    a->f24 = g1;
    a->f28 = g2;
    a->f1C = 40;
    a->f2C = g3;
    a->f16 = 1;
    a->f20 = 24;
    a->f0E = 1;
    a->f10 = 1;
    a->f1A = 1;
    a->f12 = 1;
}
