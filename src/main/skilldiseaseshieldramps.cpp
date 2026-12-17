// SkillDiseaseShield::initRamps (unit main/SkillDiseaseShield).
#include "skill.h"

#ifdef NONMATCHING
// 19/29 aligned, same size: float registers and the position of some short stores differ from retail.
extern const float D_004827A0;
extern const float D_004827A4;
extern const float D_004827A8;
extern const float D_004827AC;

void SkillDiseaseShield::initRamps()
{
    float a = D_004827A0;
    float b = D_004827A4;
    float c = D_004827A8;
    float d = D_004827AC;
    f18 = 20;
    f54 = d;
    f1A = 2;
    f28 = a;
    f2C = b;
    f4C = 2.0f;
    f44 = 5;
    f50 = c;
    f46 = 1;
    f0E = 1;
    f24 = 2.0f;
    f10 = 1;
    f12 = 1;
    f1C = 5;
    f38 = 1;
    f42 = 1;
    f3A = 1;
    f3C = 1;
}
#endif
