// SkillExplodeArrow::initRamps (unit main/ExplodeArrowProjectile).
#include "skill.h"

extern const float D_00482A18;
extern const float D_00482A1C;
extern const float D_00482A20;
extern const float D_00482A24;

// The fields are written through a volatile view: retail's store order survives only that way.
struct ExplodeArrowRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46;
    char p48[4];
    volatile float f4C, f50, f54;
};

void SkillExplodeArrow::initRamps()
{
    ExplodeArrowRampView *a = (ExplodeArrowRampView *)this;
    float g1 = D_00482A18, g2 = D_00482A1C, g3 = D_00482A20, g4 = D_00482A24;
    float two = 2.0f, five = 5.0f, one = 1.0f;
    a->f54 = one;
    a->f18 = 0x7D;
    a->f24 = g1;
    a->f1A = 0x1A1;
    a->f28 = g2;
    a->f12 = 5;
    a->f1C = 0x32;
    a->f2C = g3;
    a->f20 = 0x44;
    a->f34 = g4;
    a->f42 = 2;
    a->f4C = two;
    a->f44 = 0x190;
    a->f50 = five;
    a->f3C = 1;
    a->f46 = 0x2D;
    a->f0E = 1;
    a->f10 = 1;
    a->f16 = 1;
    a->f38 = 1;
    a->f3A = 1;
}
