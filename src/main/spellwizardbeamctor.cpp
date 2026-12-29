// SpellWizardBeam's constructor (unit main/SkillWizardBeam), on its own: the spell is declared only as far as the
// constructor uses it (same arrangement as spellconeoffirector.cpp).
#include "list.h"
#include "vec.h"

extern unsigned int syncRandState;
extern char D_004864C0[];   // "fx.lmp"
extern char D_00479590[];   // "spel_bw_beam.anm"

short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a);
unsigned int hsv(float h, float s, float v);
extern "C" float fmodf(float, float);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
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
        caster = c;
        skill = s;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    int eRand();
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellWizardBeam : public Spell {
public:
    char f18;                   // 0x18
    char f19;                   // 0x19
    char f1A;                   // 0x1A
    char pad1B;
    int trailA;                 // 0x1C
    int trailB;                 // 0x20
    int trailC;                 // 0x24
    char pad28[0xB8 - 0x28];
    int nm;                     // 0xB8
    int trailD[6];              // 0xBC
    int trailE[6];              // 0xD4
    char padEC[0x32C - 0xEC];
    float ramp[6];              // 0x32C
    float f344;
    float f348;
    float f34C;
    struct { int trail; int v; } bolt[5];       // 0x350
    int color;                  // 0x378
    int trailF;                 // 0x37C
    void operator delete(void *p) { blockFree(p); }
    SpellWizardBeam(int rank, Creature *caster, Skill *skill);
    virtual ~SpellWizardBeam();
    virtual void run(Point3 p, short heading);
};

// A beam of three coloured trails plus a bolt per slot, the colours picked from a random hue (and the hue half a turn
// round); the skill's rank sets how many trail pairs follow.
SpellWizardBeam::SpellWizardBeam(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    float h = (float)eRand() * 0.0000152587890625f;
    unsigned c1 = hsv(h, 0.8f, 1.0f);
    trailA = P_StartTrail(1, 200, 2.0f, 5, c1 & 0xFF, (c1 >> 8) & 0xFF, (c1 >> 16) & 0xFF, 128);
    h += 0.5f;
    unsigned c2 = hsv(fmodf(h, 1.0f), 0.9f, 1.0f);
    unsigned c3 = hsv(fmodf(h, 1.0f), 0.6f, 1.0f);
    trailB = P_StartTrail(1, 100, 2.0f, 5, c2 & 0xFF, (c2 >> 8) & 0xFF, (c2 >> 16) & 0xFF, 128);
    trailC = P_StartTrail(1, 100, 2.0f, 5, c3 & 0xFF, (c3 >> 8) & 0xFF, (c3 >> 16) & 0xFF, 128);
    f19 = 0;
    f1A = 0;
    for (int i = 0; i < 5; i++) {
        bolt[i].v = -100000;
        bolt[i].trail = P_StartTrail(6, 4000, 2.0f, 5, c1 & 0xFF, (c1 >> 8) & 0xFF, (c1 >> 16) & 0xFF, 32);
    }
    f348 = f34C = (float)(skill->getRankValue(1, rank) * 2);
    f344 = (float)(skill->getRankValue(3, rank) * 3);
    for (int i = 0; i < 6; i++)
        ramp[i] = f344;
    color = c1;
    trailF = P_StartTrail(1, 300, 2.0f, 5, c1 & 0xFF, (c1 >> 8) & 0xFF, (c1 >> 16) & 0xFF, 128);
    nm = skill->getRankValue(2, rank);
    if (nm >= 7)
        nm = 6;
    for (int i = 0; i < nm; i++) {
        trailD[i] = P_StartTrail(1, 100, 2.0f, 5, c1 & 0xFF, (c1 >> 8) & 0xFF, (c1 >> 16) & 0xFF, 128);
        trailE[i] = P_StartTrail(1, 100, 2.0f, 5, c2 & 0xFF, (c2 >> 8) & 0xFF, (c2 >> 16) & 0xFF, 128);
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004864C0, D_00479590), caster->pos, 1.0f);
}

// The particles of the unit.
#include "particle.h"
ParticleDef wizardbeamParticle1(295, 195, 111, 413, 226, 11, 14, -11, 4.0f, 6.0f, 0.0f, 2, 1, 0, 0);
ParticleDef wizardbeamParticle2(130, 116, 76, 87, 194, 120, 74, 0, 25.0f, 85.0f, 0.0f, 1, 1, 6, 0);
ParticleDef wizardbeamParticle3(0, 0, 0, 64, 34, 30, 21, 0, 0.0f, 80.0f, 0.0f, 2, 0, 6, 0);
