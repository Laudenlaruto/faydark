// SkillWizardBeam::getRankDescription (unit main/SkillWizardBeam).
#include "skill.h"

extern const char D_004795D0[];     // "wizardbeam_rankdesc2"
extern const char D_004795E8[];     // "wizardbeam_rankdesc1"

static inline float scaled(int v)
{
    float x = (float)v;
    float y = x + x * 0.2f;
    return (float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
}

void SkillWizardBeam::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (c != 0)
        usprintf(buf, textGetString((char *)D_004795D0), (float)a, scaled(a), (float)b, (float)c, (float)d, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_004795E8), (float)a, scaled(a), (float)b, 0, 0, 0, 0, 0);
}
