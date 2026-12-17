// SkillFireStorm::initRamps (unit main/SkillFireStorm).
#include "skill.h"

#ifdef NONMATCHING
// 16/28 aligned, same size: float registers and the order of the constant loads differ from retail.
extern const float D_00482920;
extern const float D_00482924;

void SkillFireStorm::initRamps()
{
    f54 = D_00482924;
    f18 = 78;
    f24 = 5.0f;
    f2C = D_00482920;
    f4C = 2.0f;
    f3C = 1;
    f46 = 2;
    f0E = 1;
    f10 = 1;
    f1A = 2;
    f28 = D_00482920;
    f12 = 1;
    f1C = 2;
    f38 = 1;
    f42 = 2;
    f3A = 1;
    f44 = 2;
    f50 = D_00482924;
}
#endif
