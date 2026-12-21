// SkillBlessed (main/SkillBlessed).
#include "skill.h"


// Sets the per-rank ramps, ramp by ramp.
void SkillBlessed::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 90;
    rampRate[0] = 10.0f;
    rampLevel[1] = 1;
    rampBase[1] = 30;
    rampRate[1] = 0;
    rampLevel[2] = 1;
    rampBase[2] = 1;
    rampRate[2] = 0.3334f;
    rampLevel[4] = 1;
    rampBase[4] = 1;
    rampRate[4] = 1.0f;
}

// The running spell, as far as its skill lookups go: the slot it was cast from and the skill that scales it. (skill.h's
// Spell is the skill base, so the running spell is declared here by what it reads.)
class SpellBlessed {
public:
    signed char slot;           // 0x00
    char pad01[7];
    Skill *skill;               // 0x08
    int getRegenAmount();
};

int SpellBlessed::getRegenAmount()
{
    return skill->getRankValue(0, slot);
}
