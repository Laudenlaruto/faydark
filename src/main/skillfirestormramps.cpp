// SkillFireStorm::initRamps (unit main/SkillFireStorm).
#include "skill.h"

extern const float D_00482920;
extern const float D_00482924;

// The fields are written through a volatile view: retail's store order survives only that way.
struct FireStormRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46;
    char p48[4];
    volatile float f4C, f50, f54;
};

void SkillFireStorm::initRamps()
{
    FireStormRampView *a = (FireStormRampView *)this;
    float g20 = D_00482920, g24 = D_00482924;
    float five = 5.0f, two = 2.0f;
    a->f54 = g24;
    a->f18 = 0x4E;
    a->f24 = five;
    a->f2C = g20;
    a->f4C = two;
    a->f3C = 1;
    a->f46 = 2;
    a->f0E = 1;
    a->f10 = 1;
    a->f1A = 2;
    a->f28 = g20;
    a->f12 = 1;
    a->f1C = 2;
    a->f38 = 1;
    a->f42 = 2;
    a->f3A = 1;
    a->f44 = 2;
    a->f50 = g24;
}
