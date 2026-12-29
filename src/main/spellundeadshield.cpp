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
    float x, y, z;                 // 0x30
    ~Light();
    Light() { mode = 0; castsFloorLight = 0; }
    Light(Point3, short, short, short, short, float, float);    // lightset.h
};
void lightAdd(Light *l);
void lightDeactivate(Light *l);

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
        caster = c;
        skill = s;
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

#include "lightset.h"

// Matched by the permuter farm (3 changed lines from the draft).
SpellUndeadShield::SpellUndeadShield(int r, Creature *c, Skill *s)
    : Spell(r, c, s), light(c->pos, 250, 200, 100, 150, 0.0f, 0.400001f)
{
    frames = frameNm + skill->getRankValue(1, rank) * 60;
    power = 85;
    particles = P_CreateParticleSystem();
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486448, D_00479018), caster->pos, 1.0f);
    soundMakePersistant(sound);
}

SpellUndeadShield::~SpellUndeadShield()
{
    soundStopSound(sound);
    sound = -1;
    P_DeleteParticleSystem(particles);
    lightDeactivate(&light);
}

// The particles of the unit.
#include "particle.h"
ParticleDef undeadshieldParticle1(86, 126, 250, 255, 4, 63, 105, 255, 20.0f, 0.0f, 1.0f, 0, 2, 15, 0);
ParticleDef undeadshieldParticle2(200, 200, 200, 50, 255, 0, 0, 0, 36.0f, -1.0f, 0.0f, 1, 1, 6, 0);
