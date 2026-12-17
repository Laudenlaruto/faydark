// SkillHarmTouch (main/SkillHarmTouch).
#include "skill.h"
#include "vec.h"

extern const char D_00477FD0[];
extern const float D_004828A8;
extern const float D_004828AC;
extern const float D_004828B0;
extern const float D_004828B4;

#ifdef NONMATCHING
// Drafts (declared under NONMATCHING in skill.h).
// ctor 10/12: only the order of `li a1,300` / `li a2,7` differs; the permuter only gets there with a dummy local.
SkillHarmTouch::SkillHarmTouch()
{
    f0C = 300;
    name = D_00477FD0;
    f08 = 7;
    f04 = 0;
}
#endif

// The fields are written through a volatile view: retail's store order survives only that way.
struct HarmTouchRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46;
    char p48[4];
    volatile float f4C;
    volatile int f50;
};

void SkillHarmTouch::initRamps()
{
    HarmTouchRampView *a = (HarmTouchRampView *)this;
    float g1 = D_004828A8, g2 = D_004828AC, g3 = D_004828B0, g4 = D_004828B4;
    a->f18 = 0x1A4;
    a->f24 = g1;
    a->f28 = g2;
    a->f20 = 0xD2;
    a->f34 = g3;
    a->f42 = 5;
    a->f4C = g4;
    a->f3A = 1;
    a->f44 = 4;
    a->f50 = 0;
    a->f0E = 1;
    a->f10 = 1;
    a->f1A = 5;
    a->f16 = 1;
    a->f38 = 1;
}
