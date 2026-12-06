// SpellCharge::getYawScale (main/SkillCharge).
#include "skill.h"

extern const float D_00482720;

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
    return skill->getRankValue(3, slot) * D_00482720;
}
