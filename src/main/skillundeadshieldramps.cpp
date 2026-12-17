// Unit main/SkillUndeadShield (the skill's per-rank ramps; its spells are in skillundeadshield.cpp).
#include "skill.h"

extern const float D_00482CF0;

// f18 is not volatile on this skill, so it gets its own view.
struct UndeadShieldView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16;
    short f18;
    volatile short f1A, f1C, f1E, f20;
    char p22[2];
    volatile float f24, f28, f2C;
};

void SkillUndeadShield::initRamps()
{
    UndeadShieldView *a = (UndeadShieldView *)this;
    float x = 5.0f;
    int one = 1;
    float d = D_00482CF0;
    float y = 3.0f;
    a->f18 = 5;
    a->f2C = y;
    a->f24 = x;
    a->f1A = 10;
    a->f28 = d;
    a->f12 = one;
    a->f1C = 3;
    a->f0E = one;
    a->f10 = one;
}
