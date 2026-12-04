// canCast of the skills that refuse a second copy of their spell. (skill.h redeclares Spell, which creature.h owns,
// so the skill classes are declared here by the one method they define.)
#include "creature.h"

class SpellDiseaseTrail : public Spell {
};

class SpellDiseaseShield : public Spell {
};

class SpellFireFlares : public Spell {
};

class SpellBlessed : public Spell {
};

class SpellAncestralCall : public Spell {
};

class SpellLightningWeapons : public Spell {
};

class SpellFireWeapons : public Spell {
};

class SpellColdWeapons : public Spell {
};

class SpellCriticalHit : public Spell {
};

class SpellUndeadShield : public Spell {
};

class SpellHammerOfWrath : public Spell {
};

class SpellRangerCriticalHit : public Spell {
};

class SkillDiseaseTrail {
public:
    int canCast(Creature *c);
};

class SkillDiseaseShield {
public:
    int canCast(Creature *c);
};

class SkillFireFlares {
public:
    int canCast(Creature *c);
};

class SkillBlessed {
public:
    int canCast(Creature *c);
};

class SkillAncestralCall {
public:
    int canCast(Creature *c);
};

class SkillLightningWeapons {
public:
    int canCast(Creature *c);
};

class SkillFireWeapons {
public:
    int canCast(Creature *c);
};

class SkillColdWeapons {
public:
    int canCast(Creature *c);
};

class SkillCriticalHit {
public:
    int canCast(Creature *c);
};

class SkillUndeadShield {
public:
    int canCast(Creature *c);
};

class SkillHammerOfWrath {
public:
    int canCast(Creature *c);
};

class SkillRangerCriticalHit {
public:
    int canCast(Creature *c);
};

// The trail can't be cast while one is already running.
int SkillDiseaseTrail::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellDiseaseTrail));
}

// Neither can the shield.
int SkillDiseaseShield::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellDiseaseShield));
}

int SkillFireFlares::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellFireFlares));
}

int SkillBlessed::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellBlessed));
}

int SkillAncestralCall::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellAncestralCall));
}

int SkillLightningWeapons::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellLightningWeapons));
}

int SkillFireWeapons::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellFireWeapons));
}

int SkillColdWeapons::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellColdWeapons));
}

int SkillCriticalHit::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellCriticalHit));
}

int SkillUndeadShield::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellUndeadShield));
}

int SkillHammerOfWrath::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellHammerOfWrath));
}

int SkillRangerCriticalHit::canCast(Creature *c)
{
    return !c->checkIfSpellIsRunning(typeid(SpellRangerCriticalHit));
}
