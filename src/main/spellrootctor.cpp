// SpellRoot::SpellRoot and ::~SpellRoot (unit main/SkillRoot), on their own: the skill virtuals and the spell's layout are
// declared by what is used (same arrangement as spellfireweaponsctor.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);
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

class SpellRoot : public Spell {
public:
    int f18;                    // 0x18
    int f1C;                    // 0x1C
    int length;                 // 0x20: seconds the root holds
    int particles;              // 0x24: the particle system id
    SpellRoot(int rank, Creature *caster, Skill *skill);
    virtual ~SpellRoot();
    virtual void run(Point3 p, short heading);
    void operator delete(void *p) { blockFree(p); }
};

SpellRoot::SpellRoot(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    f1C = 0;
    particles = P_CreateParticleSystem();
    length = skill->getRankValue(1, rank);
}

SpellRoot::~SpellRoot()
{
    P_DeleteParticleSystem(particles);
}
