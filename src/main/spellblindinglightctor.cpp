// SpellBlindingLight's constructor (unit main/SkillBlindingLight), on its own: the spell is declared only as far as the
// constructor uses it (same arrangement as spellwizardbeamctor.cpp).
#include "list.h"
#include "vec.h"

extern unsigned int syncRandState;
extern int frameNm;
void blockFree(void *p);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
};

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
        skill = s;
        caster = c;
        list04.first = 0;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellBlindingLight : public Spell {
public:
    int endFrame;               // 0x18: the frame the light fades
    Creature *target;           // 0x1C
    void operator delete(void *p) { blockFree(p); }
    SpellBlindingLight(int rank, Creature *target, Creature *caster, Skill *skill);
    virtual ~SpellBlindingLight();
    virtual void run(Point3 p, short heading);
};

// Remembers who is blinded and when it wears off: the skill's third rank value, in seconds.
SpellBlindingLight::SpellBlindingLight(int r, Creature *t, Creature *c, Skill *s) : Spell(r, c, s)
{
    endFrame = frameNm + s->getRankValue(2, r) * 60;
    target = t;
}
