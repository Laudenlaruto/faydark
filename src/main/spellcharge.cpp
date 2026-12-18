// SpellCharge's destructor (unit main/SkillCharge), on its own: Spell's inlined base destructor and the Light member are
// declared here as the other standalone spell files do (see spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);
void P_DeleteTrail(int id);

// A light, as far as the charge touches it (the shared declaration is in light.h).
struct Light {
    char pad00[0x30];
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
    virtual void run(int p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellCharge : public Spell {
public:
    char pad18[0x1C - 0x18];
    int trail[10];              // 0x1C
    char pad44[0x4C - 0x44];
    Light light;                // 0x4C
    virtual ~SpellCharge();
    void operator delete(void *p) { blockFree(p); }
};

SpellCharge::~SpellCharge()
{
    lightDeactivate(&light);
    for (int i = 0; i < 10; i++)
        P_DeleteTrail(trail[i]);
}
