// Unit main/SkillShieldBash: the text about the skill, and the particles of the unit.
#include "skill.h"
#include "particle.h"

extern const char D_00479C10[];  // "shieldbash_rankdesc1"
extern const char D_00479C28[];  // "shieldbash_rankdesc2"

// The text about the skill at a rank.
void SkillShieldBash::getRankDescription(unsigned short *buf, int level)
{
    int lo, hi;
    getRange(0.2f, 0, level, 0, &lo, &hi);
    int b = getRankValue(1, level);
    int c = getRankValue(2, level);
    int d = getRankValue(3, level);
    if (d == 1)
        usprintf(buf, textGetString((char *)D_00479C10), (float)lo, (float)hi, (float)b, (float)c, 0, 0, 0, 0);
    else
        usprintf(buf, textGetString((char *)D_00479C28), (float)lo, (float)hi, (float)d, (float)b, (float)c, 0, 0, 0);
}

// The particles of the unit.
extern ParticleDef effectParticle asm("effectParticle_008D84C0");
ParticleDef effectParticle(190, 174, 91, 101, 2, 6, 38, 67, -10.0f, 12.0f, 0.0f, 0, 2, 8, 0);
