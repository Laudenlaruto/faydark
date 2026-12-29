// SpellConeOfFrost's constructor (unit main/SkillConeOfFrost), on its own: the skill virtuals and the spell's layout
// are declared by what is used (same arrangement as spellcriticalhitctor.cpp).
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
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern char D_00486430[];   // "fx.lmp"
extern char D_00478FA8[];   // "spel_ew_cfrost.anm"

void blockFree(void *p);

class SpellConeOfFrost : public Spell {
public:
    Light light;                // 0x18
    int sound;                  // 0x54: the cast sound
    void operator delete(void *p) { blockFree(p); }
    SpellConeOfFrost(int rank, Creature *caster, Skill *skill);
    virtual ~SpellConeOfFrost();
    virtual void run(Point3 p, short heading);
};

#include "lightset.h"
#include "vec.h"

// A pale blue light just above the caster while the cone is cast, and the cast sound.
SpellConeOfFrost::SpellConeOfFrost(int r, Creature *c, Skill *s) : Spell(r, c, s), light(c->pos + Point3(0.0f, 0.0f, 60.0f), 77, 76, 187, 0, 156.0f, 0.0f)
{
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486430, D_00478FA8), caster->pos, 1.0f);
}


void soundStopSound(int id);

// Stops the cast sound; the light and the spell's list are torn down by the members.
SpellConeOfFrost::~SpellConeOfFrost()
{
    soundStopSound(sound);
}

// The particles of the unit.
#include "particle.h"
ParticleDef primary(36, 30, 150, 51, 103, 123, 143, 0, 33.0f, 25.0f, -1.03f, 1, 1, 5, 0);
ParticleDef puff(110, 108, 105, 123, 63, 56, 141, 0, 54.0f, 70.0f, 0.07f, 1, 0, 6, 0);
ParticleDef ice(100, 154, 238, 103, 120, 117, 114, 4, 8.0f, 8.0f, -6.03f, 2, 0, 8, 0);
