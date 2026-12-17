// Unit main/SkillFireArrow (and the cold arrow beside it).
#include "skill.h"

extern const float D_00482950;
extern const float D_00482954;
extern const float D_00482958;
extern const float D_0048295C;

// The fields are written through a volatile view: retail's store order survives only that way.
struct ArrowRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42;
    char p44[8];
    volatile float f4C;
};

// Sets the per-rank ramps: base values and the rate each rank adds.
void SkillFireArrow::initRamps()
{
    ArrowRampView *a = (ArrowRampView *)this;
    float g1 = D_00482950, g2 = D_00482954, g3 = D_00482958, g4 = D_0048295C;
    float two = 2.0f;
    a->f18 = 0x1F;
    a->f4C = two;
    a->f24 = g1;
    a->f1A = 0x18B;
    a->f28 = g2;
    a->f1C = 8;
    a->f2C = g3;
    a->f20 = 0x19;
    a->f34 = g4;
    a->f38 = 1;
    a->f42 = 2;
    a->f0E = 1;
    a->f10 = 1;
    a->f12 = 1;
    a->f16 = 1;
}

extern const float D_00482988;
extern const float D_0048298C;
extern const float D_00482990;
extern const float D_00482994;
extern const float D_00482998;

void SkillColdArrow::initRamps()
{
    ArrowRampView *a = (ArrowRampView *)this;
    float g1 = D_00482988, g2 = D_0048298C, g3 = D_00482990, g4 = D_00482994, g5 = D_00482998;
    float two = 2.0f;
    a->f18 = 0x28;
    a->f4C = two;
    a->f24 = g1;
    a->f1A = 0x1F2;
    a->f28 = g2;
    a->f1C = 6;
    a->f2C = g3;
    a->f1E = 3;
    a->f30 = g4;
    a->f20 = 0xE;
    a->f34 = g5;
    a->f38 = 1;
    a->f42 = 2;
    a->f0E = 1;
    a->f10 = 1;
    a->f12 = 1;
    a->f14 = 1;
    a->f16 = 1;
}
