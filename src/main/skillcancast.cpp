// canCast of the disease skills that refuse a second copy of their spell. (skill.h redeclares Spell, which creature.h owns,
// so the two skill classes are declared here by the one method they define.)
#include "creature.h"

class SpellDiseaseTrail : public Spell {
};

class SpellDiseaseShield : public Spell {
};

class SkillDiseaseTrail {
public:
    int canCast(Creature *c);
};

class SkillDiseaseShield {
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
