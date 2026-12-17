// SkillDiseaseShield::initRamps (unit main/SkillDiseaseShield).
#include "skill.h"

extern const float D_004827A0;
extern const float D_004827A4;
extern const float D_004827A8;
extern const float D_004827AC;

// The fields are written through a volatile view: retail's store order survives only that way.
struct ShieldRampView {
    char p00[0xE];
    volatile short f0E, f10, f12;
    char p14[4];
    volatile short f18, f1A, f1C;
    char p1E[6];
    volatile float f24, f28, f2C;
    char p30[8];
    volatile short f38, f3A, f3C;
    char p3E[4];
    volatile short f42, f44, f46;
    char p48[4];
    volatile float f4C, f50, f54;
};

void SkillDiseaseShield::initRamps()
{
    ShieldRampView *p = (ShieldRampView *)this;
    short one = 1, five = 5;
    float two = 2.0f, a = D_004827A0, b = D_004827A4, c = D_004827A8, d = D_004827AC;
    p->f18 = 20;
    p->f54 = d;
    p->f1A = 2;
    p->f28 = a;
    p->f2C = b;
    p->f4C = two;
    p->f44 = five;
    p->f50 = c;
    p->f46 = one;
    p->f0E = one;
    p->f24 = two;
    p->f10 = one;
    p->f12 = one;
    p->f1C = five;
    p->f38 = one;
    p->f42 = one;
    p->f3A = one;
    p->f3C = one;
}
