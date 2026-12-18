// SkillFireFlares::getRankDescription (unit main/SkillFireFlares).
#include "skill.h"

extern const char D_00478610[];
extern const char D_00478628[];
extern const char D_00478640[];

static inline float scaled(int v)
{
    float x = (float)v;
    float y = x + x * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

void SkillFireFlares::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (b != 0)
        usprintf(buf, textGetString((char *)D_00478610), (float)a, scaled(a), (float)b, scaled(b), (float)d, (float)c, 0, 0);
    else if (d == 1)
        usprintf(buf, textGetString((char *)D_00478628), (float)a, scaled(a), (float)d, (float)c, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00478640), (float)a, scaled(a), (float)d, (float)c, 0, 0, 0, 0);
}
