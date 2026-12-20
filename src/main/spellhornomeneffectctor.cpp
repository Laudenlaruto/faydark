// SpellHornOmenEffect::SpellHornOmenEffect and ::~SpellHornOmenEffect (unit main/SpellHornOmenEffect), on their own: same arrangement as
// spellclericrootctor.cpp.
#include "list.h"
#include "item.h"

void blockFree(void *p);
extern int frameNm;
int P_CreateParticleSystem();
void P_DeleteParticleSystem(int id);
extern unsigned int syncRandState;

class Creature;

// The player skill, as far as a spell reads it: the vptr sits at 0x60.
class Skill {
public:
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
};

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(int r, Creature *c, Skill *s)
    {
        rank = r;
        caster = c;
        skill = s;
        list04.first = 0;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellHornOmenEffect : public Spell {
public:
    int endFrame;               // 0x18
    int particles;              // 0x1C: the particle system id
    SpellHornOmenEffect(int rank, Creature *caster, Skill *skill);
    virtual ~SpellHornOmenEffect();
    virtual void run(Point3 p, short heading);
    void operator delete(void *p) { blockFree(p); }
};

SpellHornOmenEffect::SpellHornOmenEffect(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    rank = r;
    caster = c;
    skill = s;
    particles = P_CreateParticleSystem();
    endFrame = frameNm + 0x258;
}

SpellHornOmenEffect::~SpellHornOmenEffect()
{
    P_DeleteParticleSystem(particles);
}

