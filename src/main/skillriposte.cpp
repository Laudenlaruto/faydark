// SkillRiposte (main/SkillRiposte).
#include "skill.h"
#include "vec.h"


#ifdef NONMATCHING
// 15/21: stores of the shared constant 1 are scheduled differently (f38 hoisted); permuter reached 20 only.
void SkillRiposte::initRamps()
{
    f18 = 20;
    f24 = 4.0f;
    f1A = 10;
    f42 = 2;
    f4C = 2.000009f;
    f3A = 1;
    f44 = 15;
    f50 = 0.0f;
    f0E = 0;
    f10 = (f38 = 1);
    f28 = 0.0f;
}

#endif

int SkillRiposte::cast(int rank, Creature *c, Point3 at, short heading)
{
    return 0;
}
