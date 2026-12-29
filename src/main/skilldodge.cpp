// SkillDodge (main/SkillDodge).
#include "skill.h"



SkillDodge::SkillDodge() : Skill(30, 3)
{
    name = "dodge";
    flags = 0;
}

void SkillDodge::initRamps()
{
    f24 = 2.999984f;
    f0E = 1;
    f38 = 1;
    f18 = 5;
    f42 = 5;
    f4C = 1.0f;
}

void SkillDodge::getRankDescription(unsigned short *buf, int level)
{
    int v = getRankValue(0, level);
    usprintf(buf, textGetString("dodge_rankdesc"), (float)v, 0, 0, 0, 0, 0, 0, 0);
}

float SkillDodge::getEnergyCost(int level)
{
    getRank(level, 1);
    return 0.0f;
}

float SkillDodge::getDeflectionChance(int level)
{
    if (!level)
        return 0.0f;
    int rank = getRank(level, 1);
    return getRankValue(0, rank) * 0.01f;
}
