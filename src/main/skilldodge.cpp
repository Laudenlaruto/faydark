// SkillDodge (main/SkillDodge).
#include "skill.h"

extern const char D_00478EB8[];  // "dodge_rankdesc"
extern const float D_00482C58;
extern const float D_00482C5C;

extern const char D_00486400[];  // "dodge"

SkillDodge::SkillDodge() : Skill(30, 3)
{
    name = D_00486400;
    f04 = 0;
}

void SkillDodge::initRamps()
{
    f24 = D_00482C58;
    f0E = 1;
    f38 = 1;
    f18 = 5;
    f42 = 5;
    f4C = 1.0f;
}

void SkillDodge::getRankDescription(unsigned short *buf, int level)
{
    int v = getRankValue(0, level);
    usprintf(buf, textGetString((char *)D_00478EB8), (float)v, 0, 0, 0, 0, 0, 0, 0);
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
    return getRankValue(0, rank) * D_00482C5C;
}
