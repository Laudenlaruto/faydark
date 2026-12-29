// Unit main/SkillAncestralCall: the text about the skill, and the particles of the unit.
#include "skill.h"
#include "particle.h"

extern const char D_004788A0[];  // "ancestralcall_rankdesc2"
extern const char D_004788B8[];  // "ancestralcall_rankdesc1"

// The text about the skill at a rank.
void SkillAncestralCall::getRankDescription(unsigned short *buf, int level)
{
    int a = getRankValue(0, level);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (d)
        usprintf(buf, textGetString((char *)D_004788A0), (float)a, (float)b, (float)c, (float)d, 0, 0, 0, 0);
    else    // d is 0 here; retail reuses (float)d for every unused argument
        usprintf(buf, textGetString((char *)D_004788B8), (float)a, (float)b, (float)c, (float)d, (float)d, (float)d,
                 (float)d, (float)d);
}

// The particles of the unit.
ParticleDef callParticle(74, 72, 166, 72, 48, 9, 299, 64, 6.5f, 0.0f, 0.0f, 2, 1, 7, 0);
