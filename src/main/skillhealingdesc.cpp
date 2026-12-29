// Unit main/SkillHealing: the text about the skill, and the particles of the unit.
#include "skill.h"
#include "particle.h"

extern const char D_00478EF8[];  // "healing_rankdesc1"
extern const char D_00478F10[];  // "healing_rankdesc2"

// The text about the skill at a rank.
void SkillHealing::getRankDescription(unsigned short *buf, int level)
{
    if (level < 5)
        usprintf(buf, textGetString((char *)D_00478EF8), getRankValue(0, level), 0, 0, 0, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00478F10), getRankValue(0, level), getRankValue(1, level),
                 getRankValue(2, level), 0, 0, 0, 0, 0);
}

// The particles of the unit.
extern ParticleDef aura asm("aura_008D7770");
ParticleDef aura(83, 82, 6, 57, 18, 31, 8, 40, 6.0f, 1.0f, -1.0f, 2, 1, 8, 0);
