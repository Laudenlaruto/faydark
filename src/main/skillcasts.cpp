// Skill::cast bodies that only allocate and start their spell (units main/SkillColdWeapons, SkillFireWeapons,
// SkillConeOfFrost).
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class SpellColdWeapons {
public:
    SpellColdWeapons(int rank, Creature *caster, Skill *skill);
};

class SpellFireWeapons {
public:
    SpellFireWeapons(int rank, Creature *caster, Skill *skill);
};

class SpellConeOfFrost {
public:
    SpellConeOfFrost(int rank, Creature *caster, Skill *skill);
};

class SpellCriticalHit {
public:
    SpellCriticalHit(int rank, Creature *caster, Skill *skill);
};

class SpellConeOfFire {
public:
    SpellConeOfFire(int rank, Creature *caster, Skill *skill);
};

class SpellRangerCriticalHit {
public:
    SpellRangerCriticalHit(int rank, Creature *caster, Skill *skill);
};

class SpellWizardBeam {
public:
    SpellWizardBeam(int rank, Creature *caster, Skill *skill);
};

class SpellHolyShield {
public:
    SpellHolyShield(int rank, Creature *caster, Skill *skill);
};

class SpellHealing {
public:
    SpellHealing(int rank, Creature *caster, Skill *skill);
};

class SpellShieldBash {
public:
    SpellShieldBash(int rank, Creature *caster, Skill *skill);
};

class SpellCyclone {
public:
    SpellCyclone(int rank, Creature *caster, Skill *skill);
};

class SpellHarmTouch {
public:
    SpellHarmTouch(int rank, Creature *caster, Skill *skill);
};

class SpellFireFlares {
public:
    SpellFireFlares(int rank, Creature *caster, Point3 at, Skill *skill);
};

int SkillCyclone::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellCyclone *s = (SpellCyclone *)blockAlloc(0x7C);
    if (s != 0)
        new (s) SpellCyclone(rank, c, this);
    return (int)s;
}

int SkillHarmTouch::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellHarmTouch *s = (SpellHarmTouch *)blockAlloc(0x1C);
    if (s != 0)
        new (s) SpellHarmTouch(rank, c, this);
    return (int)s;
}

int SkillFireFlares::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellFireFlares *s = (SpellFireFlares *)blockAlloc(0x78);
    if (s != 0)
        new (s) SpellFireFlares(rank, c, at, this);
    return (int)s;
}

int SkillCriticalHit::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellCriticalHit *s = (SpellCriticalHit *)blockAlloc(0x5C);
    if (s != 0)
        new (s) SpellCriticalHit(rank, c, this);
    return (int)s;
}

int SkillConeOfFire::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellConeOfFire *s = (SpellConeOfFire *)blockAlloc(0x58);
    if (s != 0)
        new (s) SpellConeOfFire(rank, c, this);
    return (int)s;
}

int SkillRangerCriticalHit::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellRangerCriticalHit *s = (SpellRangerCriticalHit *)blockAlloc(0x5C);
    if (s != 0)
        new (s) SpellRangerCriticalHit(rank, c, this);
    return (int)s;
}

int SkillWizardBeam::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellWizardBeam *s = (SpellWizardBeam *)blockAlloc(0x380);
    if (s != 0)
        new (s) SpellWizardBeam(rank, c, this);
    return (int)s;
}

int SkillHolyShield::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 0x14);
    SpellHolyShield *s = (SpellHolyShield *)blockAlloc(0x28);
    if (s != 0)
        new (s) SpellHolyShield(level, c, this);
    return (int)s;
}

int SkillHealing::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 14);
    SpellHealing *s = (SpellHealing *)blockAlloc(0x28);
    if (s != 0)
        new (s) SpellHealing(level, c, this);
    return (int)s;
}

int SkillShieldBash::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 0);
    SpellShieldBash *s = (SpellShieldBash *)blockAlloc(0x28);
    if (s != 0)
        new (s) SpellShieldBash(level, c, this);
    return (int)s;
}

int SkillColdWeapons::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellColdWeapons *s = (SpellColdWeapons *)blockAlloc(0x24);
    if (s != 0)
        new (s) SpellColdWeapons(rank, c, this);
    return (int)s;
}

int SkillFireWeapons::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellFireWeapons *s = (SpellFireWeapons *)blockAlloc(0x60);
    if (s != 0)
        new (s) SpellFireWeapons(rank, c, this);
    return (int)s;
}

int SkillConeOfFrost::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 1);
    SpellConeOfFrost *s = (SpellConeOfFrost *)blockAlloc(0x58);
    if (s != 0)
        new (s) SpellConeOfFrost(level, c, this);
    return (int)s;
}
