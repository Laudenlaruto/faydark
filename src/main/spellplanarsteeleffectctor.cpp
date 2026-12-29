// SpellPlanarSteelEffect::SpellPlanarSteelEffect (unit main/SpellPlanarSteelEffect), on its own: the spell's layout is
// declared by what is used (same arrangement as spellrangercriticalhitctor.cpp).
#include "list.h"
#include "item.h"

extern unsigned int syncRandState;
extern int frameNm;
extern char D_004865B0[];       // the lump
extern char D_00479CA0[];       // "spel_gatescroll.anm"

struct AnimationHeader;
void *lumpFindResource(char *lump, char *name);
void soundPlaySequence(AnimationHeader *h, Point3 at, float volume);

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
    float x, y, z;                 // 0x30
    ~Light();
    Light() { mode = 0; castsFloorLight = 0; }
    Light(Point3, short, short, short, short, float, float);    // lightset.h
};
void lightAdd(Light *l);
void lightDeactivate(Light *l);
void blockFree(void *p);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[4];
    float f20;                  // 0x20
};

class Skill {
public:
    char pad00[0x60];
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
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellPlanarSteelEffect : public Spell {
public:
    short ramp[3];              // 0x18
    char pad1E[2];
    int f20;
    int endFrame;               // 0x24
    char pad28[8];
    Light light;                // 0x30
    SpellPlanarSteelEffect(int rank, Creature *caster, Skill *skill);
    virtual ~SpellPlanarSteelEffect();
    virtual void run(Point3 p, short heading);
    void operator delete(void *p) { blockFree(p); }
};

#include "lightset.h"

SpellPlanarSteelEffect::SpellPlanarSteelEffect(int r, Creature *c, Skill *s) : Spell(r, c, s),
      light(c->pos, 75, 75, 200, 255, 0.0f, 0.65f)
{
    rank = r;
    skill = s;
    caster = c;
    ramp[2] = (short)(c->f20 * 3.0f);
    f20 = 0;
    endFrame = frameNm + 0xF0;
    int k = 0x7FFF;
    for (int i = 0; i < 2; i++)
        ramp[i] = i * k;
    AnimationHeader *h = (AnimationHeader *)lumpFindResource(D_004865B0, D_00479CA0);
    soundPlaySequence(h, c->pos, 1.0f);
}

SpellPlanarSteelEffect::~SpellPlanarSteelEffect()
{
    lightDeactivate(&light);
}

// The particles of the unit.
#include "particle.h"
ParticleDef planarsteeleffectParticle1(150, 150, 150, 150, 105, 105, 253, 0, 7.0f, 0.0f, 0.0f, 3, 0, 8, 0);
ParticleDef planarsteeleffectParticle2(0, 0, 255, 190, 150, 150, 255, 0, 30.0f, 0.0f, -4.5f, 2, 1, 8, 0);
ParticleDef planarsteeleffectParticle3(0, 0, 255, 190, 150, 150, 255, 0, 160.0f, 100.0f, -4.5f, 2, 1, 8, 0);
ParticleDef planarsteeleffectParticle5(0, 0, 255, 190, 150, 150, 255, 0, 30.0f, 0.0f, -4.5f, 2, 2, 8, 0);
