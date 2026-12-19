// SkillHolyStrike::getRankDescription (unit main/SkillHolyStrike).
#include "skill.h"

extern const char D_00479110[];
extern const char D_00479128[];

static inline float scaled(int v)
{
    float x = (float)v;
    float y = x + x * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

void SkillHolyStrike::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    if (c != 0)
        usprintf(buf, textGetString((char *)D_00479110), (float)a, scaled(a), (float)b, scaled(b), (float)c, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00479128), (float)a, scaled(a), (float)b, scaled(b), 0, 0, 0, 0);
}
