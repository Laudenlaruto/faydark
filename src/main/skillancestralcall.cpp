// SkillAncestralCall (main/SkillAncestralCall).
#include "skill.h"

extern const float D_00482B30;
extern const float D_00482B34;

// The running spell, as far as its skill lookups go (see skillblessed.cpp).
class SpellAncestralCall {
public:
    signed char slot;           // 0x00
    char pad01[7];
    Skill *skill;               // 0x08
    float getDamageScale();
    float getAttackSpeedScale();
};

float SpellAncestralCall::getDamageScale()
{
    return skill->getRankValue(0, slot) * D_00482B30;
}

float SpellAncestralCall::getAttackSpeedScale()
{
    return skill->getRankValue(1, slot) * D_00482B34;
}
