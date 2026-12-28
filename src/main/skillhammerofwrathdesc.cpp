// SkillHammerOfWrath::getRankDescription (main/SkillHammerOfWrath), on its own like skillholystrikedesc.cpp.
#include "skill.h"

extern const char D_004793E8[];

// x raised by a fifth, to the nearest whole number.
inline float raised(int value)
{
    float y = value + value * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

// The damage of the hammer and of its blast, each from the value of the rank to a fifth more, and how long it stays.
void SkillHammerOfWrath::getRankDescription(unsigned short *buf, int level)
{
    int damage = getRankValue(0, level);
    int blast = getRankValue(1, level);
    int seconds = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_004793E8), (float)damage, raised(damage), (float)blast, raised(blast), (float)seconds, 0, 0, 0);
}
