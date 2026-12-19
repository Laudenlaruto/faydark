// SkillPoisonRain::getRankDescription (unit main/SkillPoisonRain), on its own.
#include "skill.h"

extern const char D_004799C8[];     // "poisonrain_rankdesc1"
extern const char D_004799E0[];     // "poisonrain_rankdesc2"

static inline float scaled(int v)
{
    float x = (float)v;
    float y = x + x * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

// Two texts, the second for a rank whose third value is not 1.
void SkillPoisonRain::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    if (c == 1)
        usprintf(buf, textGetString((char *)D_004799C8), (float)a, scaled(a), (float)b, (float)c, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_004799E0), (float)a, scaled(a), (float)b, (float)c, 0, 0, 0, 0);
}
