// SkillFrostStorm (main/SkillFrostStorm).
#include "skill.h"

extern const float D_00482D70;
extern const float D_00482D74;
extern const float D_00482D78;
extern const float D_00482D7C;
extern const float D_00482D80;
extern const float D_00482D84;
extern const float D_00482D88;

#ifdef NONMATCHING
// 18/45: store and constant-load scheduling differs from the original (permuter stuck at score 535).
void SkillFrostStorm::initRamps()
{
    f18 = 20;
    f58 = 1.0f;
    f24 = D_00482D70;
    f28 = D_00482D74;
    f2C = D_00482D78;
    f30 = D_00482D7C;
    f20 = 40;
    f34 = D_00482D80;
    f4C = 2.0f;
    f44 = 2;
    f50 = D_00482D84;
    f46 = 3;
    f54 = D_00482D88;
    f3E = 1;
    f48 = 31;
    f0E = 1;
    f10 = 1;
    f1A = 2;
    f12 = 1;
    f1C = 2;
    f14 = 1;
    f1E = 31;
    f16 = 1;
    f38 = 1;
    f42 = 2;
    f3A = 1;
    f3C = 1;
}
#endif
