// SpellRangerCriticalHit::SpellRangerCriticalHit (unit main/SkillRangerCriticalHit), on its own: the skill virtuals and the spell's layout
// are declared by what is used (same arrangement as spellfireweaponsctor.cpp).
#include "list.h"
#include "item.h"

int P_CreateParticleSystem();
extern unsigned int syncRandState;

struct Light {
    Light *next;                // 0x00
    Light *prev;                // 0x04
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;                 // 0x0C
    short colB;                 // 0x0E
    short f10;                  // 0x10
    unsigned short worldCol[4]; // 0x12
    char pad1A[0x1C - 0x1A];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C
    Point3 pos;                 // 0x30
    ~Light();
    Light() {}
};
void lightAdd(Light *l);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
};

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

class SpellRangerCriticalHit : public Spell {
public:
    float chance;               // 0x18: the rank's bonus
    Light light;                // 0x1C
    int particles;              // 0x58: the particle system id
    SpellRangerCriticalHit(int rank, Creature *caster, Skill *skill);
    virtual ~SpellRangerCriticalHit();
    virtual void run(Point3 p, short heading);
};

#ifdef NONMATCHING
// NONMATCHING: 69/77 aligned, same size 0x134: the scheduler orders the paired light stores differently. A light is put at the caster and a particle system set up for the glow of the hit.
SpellRangerCriticalHit::SpellRangerCriticalHit(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    Light *l = &light;
    Point3 pt = c->pos;
    l->castsFloorLight = 0;
    l->pos = pt;
    l->worldRadius = 70.0f;
    l->worldCol[2] = 0x20;
    l->radius = 70.0f;
    l->colB = 0x20;
    l->worldDirZ = 6.944443885e-05f;
    l->intensity = 6.944443885e-05f;
    l->worldCol[0] = 0x45;
    l->colR = 0x45;
    l->worldDirW = 0;
    l->colG = 0;
    l->f10 = 0;
    l->worldCol[1] = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    chance = skill->getRankValue(2, rank);
    particles = P_CreateParticleSystem();
}
#endif
