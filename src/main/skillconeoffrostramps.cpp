// SkillConeOfFrost::initRamps (unit main/SkillConeOfFrost).
#include "skill.h"

#ifdef NONMATCHING
// 18/21 aligned, same size: the scheduler hoists the last `= 1` short store, retail keeps source order.
extern const float D_00482CBC;
extern const float D_00482CC0;
extern const float D_00482CC4;
extern const float D_00482CC8;

void SkillConeOfFrost::initRamps()
{
    float a = D_00482CBC;
    float b = D_00482CC0;
    float c = D_00482CC4;
    float d = D_00482CC8;
    f18 = 225;
    f34 = d;
    f24 = a;
    f28 = b;
    f1C = 20;
    f2C = c;
    f16 = 1;
    f20 = 36;
    f0E = 1;
    f10 = 1;
    f1A = 1;
    f12 = 1;
}
#endif
