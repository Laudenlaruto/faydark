// SkillBlindingLight::getRankDescription (unit main/SkillBlindingLight).
#include "skill.h"

extern const char D_00479680[];     // "blindinglight_rankdesc"

static inline float scaled(int v)
{
    float x = (float)v;
    float y = x + x * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

void SkillBlindingLight::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    usprintf(buf, textGetString((char *)D_00479680), (float)a, (float)b, scaled(b), (float)c, (float)d, 0, 0, 0);
}
