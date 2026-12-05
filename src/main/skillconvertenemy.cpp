// SkillConvertEnemy (main/SkillConvertEnemy).
#include "skill.h"

extern const float D_004827F8;
extern const float D_004827FC;
extern const float D_00482800;

#ifdef NONMATCHING
// Draft, 11/22 aligned (add `void initRamps();` to the class in skill.h once it matches): the store and constant-load
// schedule differs from the original; the permuter only reached score 35.
void SkillConvertEnemy::initRamps()
{
    f24 = D_004827F8;
    f34 = D_00482800;
    f1A = 15;
    f28 = 1.0f;
    f1C = 40;
    f2C = D_004827FC;
    f16 = 1;
    f20 = 97;
    f0E = 1;
    f18 = 1;
    f10 = 1;
    f12 = 1;
}
#endif
