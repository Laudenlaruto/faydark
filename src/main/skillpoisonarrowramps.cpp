// SkillPoisonArrow::initRamps (unit main/SkillPoisonArrow).
#include "skill.h"

extern const float D_004829B4;
extern const float D_004829B8;
extern const float D_004829BC;
extern const float D_004829C0;
extern const float D_004829C4;
extern const float D_004829C8;

// The fields are written through a volatile view: retail's store order survives only that way.
struct PoisonArrowRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42;
    char p44[8];
    volatile float f4C;
};

void SkillPoisonArrow::initRamps()
{
    PoisonArrowRampView *a = (PoisonArrowRampView *)this;
    float g1 = D_004829B4, g2 = D_004829B8, g3 = D_004829BC, g4 = D_004829C0, g5 = D_004829C4, g6 = D_004829C8;
    a->f18 = 0x28;
    a->f4C = g6;
    a->f24 = g1;
    a->f1A = 0x16E;
    a->f28 = g2;
    a->f2C = g3;
    a->f1E = 3;
    a->f30 = g4;
    a->f20 = 0x25;
    a->f34 = g5;
    a->f38 = 1;
    a->f42 = 2;
    a->f0E = 1;
    a->f10 = 1;
    a->f12 = 1;
    a->f1C = 1;
    a->f14 = 1;
    a->f16 = 1;
}
