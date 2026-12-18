// SpellCharge's constructor and destructor (unit main/SkillCharge), on their own: Spell's inlined base constructor and the
// Light member are declared here as the other standalone spell files do (see spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);
void P_DeleteTrail(int id);
int P_StartTrail(int a, int b, float c, int d, int e, int f, int g, int h);
void P_ExtendTrail(int id, Point3 p);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, class Creature *c, float volume);
float icos(int a);
float isin(int a);
extern int frameNm;
extern unsigned int syncRandState;
extern char D_00486158[];   // "fx.lmp"
extern char D_00477A30[];   // "spel_bw_bull.anm"

// A light, as far as the charge touches it (the shared declaration is in light.h).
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

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
};

class Skill;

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

class SpellCharge : public Spell {
public:
    char pad18[0x1C - 0x18];
    int trail[10];              // 0x1C
    int frames;                 // 0x44
    int f48;                    // 0x48
    Light light;                // 0x4C
    SpellCharge(int rank, Creature *caster, Skill *skill);
    virtual ~SpellCharge();
    void operator delete(void *p) { blockFree(p); }
};

#ifdef NONMATCHING
// NONMATCHING (56/158 aligned): ours is 0x38 bytes short; retail's stack temps, the light store order and the Point3 copies
// around the trail loop (it keeps the direction in a stack Point3) differ.
// A charge: a bright blue light on the caster and ten trails spread in height ahead of them.
SpellCharge::SpellCharge(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    Point3 at = c->pos;
    light.castsFloorLight = 0;
    light.pos = at;
    light.worldDirW = 0.0f;
    light.mode = 0;
    light.worldRadius = 103.0f;
    light.radius = 103.0f;
    light.colR = 0x6C;
    light.colG = 0x66;
    light.colB = 0xD0;
    light.f10 = 0;
    light.worldCol[0] = 0x6C;
    light.worldCol[1] = 0x66;
    light.worldCol[2] = 0xD0;
    light.worldCol[3] = 0;
    light.worldDirZ = 9.425958706e-05f;
    light.intensity = 9.425958706e-05f;
    lightAdd(&light);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486158, D_00477A30), caster, 1.0f);
    frames = frameNm;
    f48 = 0;
    Point3 d;
    d.x = icos(caster->heading) * 10.0f;
    d.y = isin(caster->heading) * 10.0f;
    for (int i = 0; i < 10; i++) {
        trail[i] = P_StartTrail(1, 800, 0.7999999523f, 4, 64, 64, 128, 32);
        Point3 e;
        Point3 q;
        e.x = d.x;
        e.y = d.y;
        e.z = (float)i * 5.999999523f + 12.0f;
        q.x = caster->pos.x + e.x;
        q.y = caster->pos.y + e.y;
        q.z = caster->pos.z + e.z;
        P_ExtendTrail(trail[i], q);
    }
}
#endif

SpellCharge::~SpellCharge()
{
    lightDeactivate(&light);
    for (int i = 0; i < 10; i++)
        P_DeleteTrail(trail[i]);
}
