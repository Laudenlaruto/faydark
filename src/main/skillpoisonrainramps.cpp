// SkillPoisonRain::initRamps (unit main/SkillPoisonRain).
#include "skill.h"

extern const float D_00482FF8;
extern const float D_00482FFC;

// Volatile view with the ramp slots grouped as arrays; the int slots at 0x24..0x2C are zeroed as ints.
struct PoisonRainView {
    char p00[0xE];
    volatile short a[3];
    char p14[4];
    volatile short b[3];
    char p1E[6];
    volatile int c[3];
    char p30[8];
    volatile short d[3];
    char p3E[4];
    volatile short e[3];
    char p48[4];
    volatile float f[3];
};

void SkillPoisonRain::initRamps()
{
    PoisonRainView *p = (PoisonRainView *)this;
    float x = 2.0f;
    float a = D_00482FF8;
    float b = D_00482FFC;
    p->f[0] = x;
    p->f[2] = b;
    p->e[1] = 2;
    p->f[1] = a;
    p->d[2] = 1;
    p->e[2] = 3;
    p->a[0] = 1;
    p->b[0] = 0;
    p->c[0] = 0;
    p->a[1] = 1;
    p->b[1] = 0;
    p->c[1] = 0;
    p->a[2] = 1;
    p->b[2] = 0;
    p->c[2] = 0;
    p->d[0] = 1;
    p->e[0] = 2;
    p->d[1] = 1;
}
