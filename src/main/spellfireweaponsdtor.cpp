// SpellFireWeapons::~SpellFireWeapons (unit main/SkillFireWeapons), on its own: Spell's inlined base destructor is not
// declared in the shared headers in a form that fits (same arrangement as spellblesseddtor.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);

struct Light {
    char pad00[0x40];
    ~Light();
    Light() {}
};
void lightDeactivate(Light *l);

class Creature;
class Skill;

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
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
