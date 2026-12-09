// SpellUndeadShield's constructor and destructor (unit main/SkillUndeadShield), on their own: Spell's inlined base
// constructor and the Skill virtuals are not declared in the shared headers in a form that fits.
#include "list.h"
#include "item.h"

void blockFree(void *p);
int P_CreateParticleSystem();
void P_DeleteParticleSystem(int id);
void soundStopSound(int id);
void soundMakePersistant(int id);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern int frameNm;
extern unsigned int syncRandState;
extern char D_00486448[];   // "fx.lmp"
extern char D_00479018[];   // "spel_he_unshield.anm"

// A light, as far as the shield touches it (the shared declaration is in light.h).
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
extern const float D_00482CD0;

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

class SpellUndeadShield : public Spell {
public:
    int frames;                 // 0x18
    int power;                  // 0x1C
    Light light;                // 0x20
    int particles;              // 0x5C
    int sound;                  // 0x60

    SpellUndeadShield(int rank, Creature *caster, Skill *skill);
    virtual ~SpellUndeadShield();
    void operator delete(void *p) { blockFree(p); }
};

#ifdef NONMATCHING
// 104/108 identical, 107/108 aligned, same size: only the place of the colR store differs (retail stores it after
// radius, worldRadius and intensity, just before colB's neighbour f10; every placement tried moved other stores).
SpellUndeadShield::SpellUndeadShield(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    Light *l = &light;
    float one = 1.0f;
    float zero = 0.0f;
    Point3 at = c->pos;
    l->castsFloorLight = 0;
    l->pos = at;
    l->colR = 250;
    l->colG = 200;
    l->colB = 100;
    l->f10 = 150;
    l->worldCol[2] = 100;
    l->worldCol[1] = 200;
    l->worldCol[3] = 150;
    l->radius = zero;
    l->worldRadius = zero;
    l->worldDirZ = l->intensity = one / zero;
    l->worldDirW = D_00482CD0;
    l->worldCol[0] = 250;
    l->mode = 0;
    lightAdd(l);
    frames = frameNm + skill->getRankValue(1, rank) * 60;
    power = 85;
    particles = P_CreateParticleSystem();
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486448, D_00479018), caster->pos, one);
    soundMakePersistant(sound);
}
#endif

SpellUndeadShield::~SpellUndeadShield()
{
    soundStopSound(sound);
    sound = -1;
    P_DeleteParticleSystem(particles);
    lightDeactivate(&light);
}
