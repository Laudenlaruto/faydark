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
    Point3 pos;                 // 0x30
    ~Light();
    Light() {}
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

SpellPlanarSteelEffect::~SpellPlanarSteelEffect()
{
    lightDeactivate(&light);
}

#ifdef NONMATCHING
// NONMATCHING: 68/120 aligned, same size 0x1e8: retail divides once (1.0f / 0.0f) and stores it to both the intensity and
// worldDirZ, and keeps the rank in s3. A blue light is put at the caster and the gate scroll sound played there.
SpellPlanarSteelEffect::SpellPlanarSteelEffect(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    Light *l = &light;
    Point3 pt = c->pos;
    l->castsFloorLight = 0;
    l->pos = pt;
    l->radius = 0.0f;
    l->worldRadius = 0.0f;
    l->worldDirZ = 1.0f / l->worldRadius;
    l->worldDirW = 0.6499999762f;
    l->worldCol[1] = 0x4B;
    l->worldCol[2] = 0xC8;
    l->worldCol[3] = 0xFF;
    l->intensity = 1.0f / l->radius;
    l->colR = 0x4B;
    l->colG = 0x4B;
    l->colB = 0xC8;
    l->f10 = 0xFF;
    l->worldCol[0] = 0x4B;
    l->mode = 0;
    lightAdd(l);
    rank = r;
    skill = s;
    caster = c;
    ramp[2] = (short)(c->f20 * 3.0f);
    f20 = 0;
    endFrame = frameNm + 0xF0;
    short v = 0x7FFF;
    for (int i = 1; i >= 0; i--) {
        ramp[i] = v;
        v -= 0x7FFF;
    }
    AnimationHeader *h = (AnimationHeader *)lumpFindResource(D_004865B0, D_00479CA0);
    soundPlaySequence(h, c->pos, 1.0f);
}
#endif
