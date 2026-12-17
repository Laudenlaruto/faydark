// SkillShockOfFrost::initRamps (unit main/SkillShockOfFrost).
#include "skill.h"

extern const float D_00482F8C;
extern const float D_00482F90;
extern const float D_00482F94;

// f54 is not volatile on this skill, so it gets its own view.
struct FrostShockView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46;
    volatile float f48, f4C, f50;
    float f54;
};

void SkillShockOfFrost::initRamps()
{
    FrostShockView *a = (FrostShockView *)this;
    a->f18 = 30;
    a->f24 = D_00482F8C;
    a->f28 = 0.25f;
    a->f12 = 5;
    a->f1C = 27;
    a->f2C = 4.0f;
    a->f42 = 3;
    a->f4C = D_00482F90;
    a->f44 = 1;
    a->f50 = D_00482F94;
    a->f3C = 10;
    a->f46 = 14;
    a->f0E = 1;
    a->f10 = 5;
    a->f1A = 3;
    a->f38 = 1;
    a->f3A = 10;
    a->f54 = 2.0f;
}
