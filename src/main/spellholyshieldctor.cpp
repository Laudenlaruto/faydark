// SpellHolyShield's constructor (unit main/SkillHolyShield), on its own for the same reasons as spellminorhealingctor.cpp.
#include "list.h"
#include "item.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
class GameObject;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
int P_CreateParticleSystem(void);
extern unsigned int syncRandState;
extern char D_004863E8[];
extern char D_00478E48[];

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
};

class GlowingShaft {
public:
    GlowingShaft(Point3 pos, int life, int a, int b, int c);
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
    Spell(char r, Skill *s, Creature *c)
    {
        rank = r;
        list04.first = 0;
        skill = s;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(int p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellHolyShield : public Spell {
public:
    int f18;                    // 0x18
    int f1C;                    // 0x1C
    float absorb;               // 0x20
    int particles;              // 0x24

    SpellHolyShield(int rank, Creature *c, Skill *skill);
    virtual ~SpellHolyShield();
};

SpellHolyShield::SpellHolyShield(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004863E8, D_00478E48), (GameObject *)caster, 1.0f);
    new (blockAlloc(0x5C)) GlowingShaft(caster->pos, 0x5A, 0x56, 0x7E, 0xFA);
    f1C = 0;
    f18 = 0;
    absorb = skill->getRankValue(1, rank);
    particles = P_CreateParticleSystem();
}
