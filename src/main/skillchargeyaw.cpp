// SpellCharge::getYawScale (main/SkillCharge).
#include "skill.h"


// The running spell, as far as its skill lookups go (see skillancestralcall.cpp).
class SpellCharge {
public:
    signed char slot;           // 0x00
    char pad01[7];
    Skill *skill;               // 0x08
    float getYawScale();
};

float SpellCharge::getYawScale()
{
    return skill->getRankValue(3, slot) * 0.016f;
}
