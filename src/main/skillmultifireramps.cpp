// SkillMultiFire::initRamps (unit main/SkillMultiFire).
#include "skill.h"

extern const float D_004829F0;
extern const float D_004829F4;
extern const float D_004829F8;
extern const float D_004829FC;
extern const float D_00482A00;

// The fields are written through a volatile view: retail's store order survives only that way.
struct MultiFireRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46;
    char p48[4];
    volatile float f4C, f50, f54;
};

void SkillMultiFire::initRamps()
{
    MultiFireRampView *a = (MultiFireRampView *)this;
    float g1 = D_004829F0, g2 = D_004829F4, g3 = D_004829F8, g4 = D_004829FC;
    float two = 2.0f, four = 4.0f;
    float g5 = D_00482A00;
    short one = 1, two_s = 2;
    a->f18 = 0x78;
    a->f54 = g5;
    a->f24 = g1;
    a->f1A = 0x1DE;
    a->f28 = g2;
    a->f2C = g3;
    a->f20 = 5;
    a->f34 = g4;
    a->f4C = two;
    a->f44 = 0x1C2;
    a->f50 = four;
    a->f3C = one;
    a->f46 = two_s;
    a->f0E = one;
    a->f10 = one;
    a->f12 = one;
    a->f1C = two_s;
    a->f16 = one;
    a->f38 = one;
    a->f42 = two_s;
    a->f3A = one;
}
