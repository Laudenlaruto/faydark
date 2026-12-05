// SkillMinorHealing (main/SkillMinorHealing).
#include "skill.h"
#include "vec.h"

extern const char D_00478808[];  // "minorhealing_rankdesc"
extern const float D_00482B00;
extern const float D_00482B04;

void SkillMinorHealing::initRamps()
{
    f18 = 15;
    f24 = D_00482B00;
    f0E = 1;
    f16 = 1;
    f20 = 0xAD;
    f34 = D_00482B04;
}

void SkillMinorHealing::getRankDescription(unsigned short *buf, int level)
{
    float v = getRankValue(0, level);
    usprintf(buf, textGetString((char *)D_00478808), v, 0, 0, 0, 0, 0, 0, 0);
}

float SkillMinorHealing::getEnergyCost(int level)
{
    return getBaseValue(level, 20);
}

int SkillMinorHealing::getLevelRequirement(int level)
{
    return 20;
}

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class SpellMinorHealing {
public:
    SpellMinorHealing(int rank, Creature *c, Skill *skill);
};

int SkillMinorHealing::cast(int rank, Creature *c, Point3 at, short heading)
{
    int r = getRank(rank, 20);
    SpellMinorHealing *s = new (blockAlloc(0x24)) SpellMinorHealing(r, c, this);
    return (int)s;
}
