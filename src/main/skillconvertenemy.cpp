// SkillConvertEnemy (main/SkillConvertEnemy).
#include "skill.h"

extern const float D_004827F8;
extern const float D_004827FC;
extern const float D_00482800;

// The fields are written through a volatile view: retail's store order survives only that way.
struct ConvertEnemyRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20;
    char p22[2];
    volatile float f24, f28, f2C, f30, f34;
};

void SkillConvertEnemy::initRamps()
{
    ConvertEnemyRampView *a = (ConvertEnemyRampView *)this;
    float g1 = D_004827F8;
    float c = 1.0f;
    float g2 = D_004827FC;
    float g3 = D_00482800;
    short one = 1;
    a->f24 = g1;
    a->f34 = g3;
    a->f1A = 0xF;
    a->f28 = c;
    a->f1C = 0x28;
    a->f2C = g2;
    a->f16 = one;
    a->f20 = 0x61;
    a->f0E = one;
    a->f18 = one;
    a->f10 = one;
    a->f12 = one;
}
