// SkillBash::initRamps (unit main/SkillBash), on its own: skillbash.cpp includes player.h, which conflicts with skill.h.
#include "skill.h"
#include "rampview.h"

extern const float D_00482AB8;
extern const float D_00482ABC;
extern const float D_00482AC0;
extern const float D_00482AC4;

void SkillBash::initRamps()
{
    RampView *p = (RampView *)this;
    float a = D_00482AB8;
    float b = D_00482ABC;
    float c = D_00482AC0;
    float q = 0.25f;
    float d = D_00482AC4;
    p->f18 = 50;
    p->f34 = d;
    p->f24 = a;
    p->f1A = 20;
    p->f28 = b;
    p->f1C = 4;
    p->f2C = c;
    p->f30 = q;
    p->f16 = 1;
    p->f20 = 16;
    p->f0E = 1;
    p->f10 = 1;
    p->f12 = 1;
    p->f14 = 1;
    p->f1E = 1;
}
