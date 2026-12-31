// SpellFireWeapons::~SpellFireWeapons (unit main/SkillFireWeapons), on its own: Spell's inlined base destructor is not
// declared in the shared headers in a form that fits (same arrangement as spellblesseddtor.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);

#include "creature.h"

void lightDeactivate(Light *l);

class Creature;
class Skill;

inline Spell::~Spell() {}

class SpellFireWeapons : public Spell {
public:
    char pad18[0x20 - 0x18];
    Light light;                // 0x20
    virtual ~SpellFireWeapons();
    void operator delete(void *p) { blockFree(p); }
};

SpellFireWeapons::~SpellFireWeapons()
{
    lightDeactivate(&light);
}
