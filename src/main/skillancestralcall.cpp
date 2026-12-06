// SkillAncestralCall (main/SkillAncestralCall).
#include "skill.h"
#include "vec.h"

extern const float D_00482B30;
extern const float D_00482B34;

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

// The running spell, as far as its skill lookups go (see skillblessed.cpp).
class SpellAncestralCall {
public:
    SpellAncestralCall(int rank, Creature *caster, Skill *skill);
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

int SkillAncestralCall::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 0x14);
    SpellAncestralCall *s = (SpellAncestralCall *)blockAlloc(0x84);
    if (s != 0)
        new (s) SpellAncestralCall(level, c, this);
    return (int)s;
}
