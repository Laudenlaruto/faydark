// SpellSecondaryUndeadShield's constructor and destructor (unit main/SkillUndeadShield), on their own: Spell's
// inlined base constructor is not declared in the shared headers yet.
#include "list.h"

void *blockAlloc(int size);
void blockFree(void *p);
int P_CreateParticleSystem();
void P_DeleteParticleSystem(int id);
extern int frameNm;
extern unsigned int syncRandState;

class Creature;

class Spell {
public:
    char f00;
    ListHead list04;
    ListNode *f08;
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(Creature *c)
    {
        f00 = 0;
        list04.first = 0;
        f08 = 0;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    void operator delete(void *p) { blockFree(p); }
    virtual void run(int p, short heading);
    virtual void draw();
};

inline Spell::~Spell() {}

class SpellSecondaryUndeadShield : public Spell {
public:
    int frames;                 // 0x18
    int power;                  // 0x1C
    int particles;              // 0x20

    SpellSecondaryUndeadShield(int p, float seconds, Creature *caster);
    virtual ~SpellSecondaryUndeadShield();
};

SpellSecondaryUndeadShield::SpellSecondaryUndeadShield(int p, float seconds, Creature *caster) : Spell(caster)
{
    frames = (int)(frameNm + seconds * 60.0f);
    power = p;
    particles = P_CreateParticleSystem();
}

SpellSecondaryUndeadShield::~SpellSecondaryUndeadShield()
{
    P_DeleteParticleSystem(particles);
}
