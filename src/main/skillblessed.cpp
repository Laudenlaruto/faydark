// SkillBlessed (main/SkillBlessed).
#include "skill.h"

extern const float D_00482AE8;

void SkillBlessed::initRamps()
{
    f34 = 1.0f;
    f24 = 10.0f;
    f1A = 30;
    f2C = D_00482AE8;
    f20 = 1;
    f0E = 1;
    f10 = 1;
    f28 = 0;
    f12 = 1;
    f1C = 1;
    f16 = 1;
    f18 = 90;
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
