// SkillDismissUndead::getRankDescription (unit main/SkillDismissUndead).
#include "skill.h"

extern const char D_00479810[];     // "dismissundead_rankdesc"

static inline float scaled(int v)
{
    float x = (float)v;
    float y = x + x * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

void SkillDismissUndead::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    usprintf(buf, textGetString((char *)D_00479810), (float)b, scaled(b), (float)a, scaled(a), (float)c, 0, 0, 0);
}
