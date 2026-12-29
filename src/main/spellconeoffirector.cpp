// SpellConeOfFire's constructor (unit main/SkillConeOfFire), on its own: same arrangement as spellconeoffrostctor.cpp.
#include "list.h"
#include "item.h"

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
    float x, y, z;                 // 0x30
    ~Light();
    Light() { mode = 0; castsFloorLight = 0; }
    Light(Point3, short, short, short, short, float, float);    // lightset.h
};
void lightAdd(Light *l);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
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

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void soundMakePersistant(int id);
extern char D_004864A0[];   // "fx.lmp"
extern char D_00479468[];   // "spel_ew_cfire.anm"

void blockFree(void *p);

class SpellConeOfFire : public Spell {
public:
    Light light;                // 0x18
    int sound;                  // 0x54: the cast sound
    void operator delete(void *p) { blockFree(p); }
    SpellConeOfFire(int rank, Creature *caster, Skill *skill);
    virtual ~SpellConeOfFire();
    virtual void run(Point3 p, short heading);
};

#include "lightset.h"

// An orange light on the caster while the cone burns, and the cast sound (kept past a level change).
SpellConeOfFire::SpellConeOfFire(int r, Creature *c, Skill *s) : Spell(r, c, s),
      light(c->pos, 0xFF, 0x7D, 0, 0x42, 0.0f, 0.601f)
{
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_004864A0, D_00479468), caster->pos, 1.0f);
    soundMakePersistant(sound);
}

// The particles of the unit.
#include "particle.h"
ParticleDef coneoffireParticle1(295, 195, 111, 413, 226, 11, 14, -11, 4.0f, 6.0f, 0.0f, 2, 1, 0, 0);
ParticleDef coneoffireParticle2(130, 116, 76, 87, 194, 120, 74, 0, 25.0f, 85.0f, 0.0f, 1, 1, 6, 0);
ParticleDef coneoffireParticle3(0, 0, 0, 64, 34, 30, 21, 0, 0.0f, 80.0f, 0.0f, 2, 0, 6, 0);
