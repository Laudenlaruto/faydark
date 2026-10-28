// SkillArchery (main/SkillArchery).
#include "skill.h"

extern const char D_00478568[];  // "archery_rankdesc"
extern const float D_00482A2C;
extern const float D_00482A30;

extern const char D_004862B0[];  // "archery"

SkillArchery::SkillArchery() : Skill(30, 3)
{
    name = D_004862B0;
    f04 = 0;
}

void SkillArchery::initRamps()
{
    f24 = D_00482A2C;
    f18 = 15;
    f0E = 1;
    f16 = 1;
    f20 = 1;
    f34 = 1.0f;
}

void SkillArchery::getRankDescription(unsigned short *buf, int level)
{
    float v = getRankValue(0, level);
    usprintf(buf, textGetString((char *)D_00478568), v, 0, 0, 0, 0, 0, 0, 0);
}

float SkillArchery::getEnergyCost(int level)
{
    return getBaseValue(level, 20);
}

float SkillArchery::getDamageScale(int level)
{
    int rank = getRank(level, 20);
    return getRankValue(0, rank) * D_00482A30;
}
