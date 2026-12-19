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

#ifdef NONMATCHING
// NONMATCHING: 58/94 aligned, size 0x168 vs 0x178; retail interleaves the stack Point3 setup with the inlined Spell base
// constructor and copies the sound position through a temporary.
// A pale blue light just above the caster while the cone is cast, and the cast sound.
SpellConeOfFrost::SpellConeOfFrost(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    Light *l = &light;
    Point3 lp;
    Point3 off;
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 60.0f;
    lp.x = c->pos.x + off.x;
    lp.y = c->pos.y;
    lp.z = c->pos.z + off.z;
    l->castsFloorLight = 0;
    l->pos = lp;
    l->radius = 156.0f;
    l->intensity = 4.109138536e-05f;
    l->worldRadius = 156.0f;
    l->worldDirZ = 4.109138536e-05f;
    l->worldDirW = 0.0f;
    l->worldCol[0] = 0x4D;
    l->worldCol[1] = 0x4C;
    l->colR = 0x4D;
    l->colG = 0x4C;
    l->colB = 0xBB;
    l->f10 = 0;
    l->worldCol[2] = 0xBB;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486430, D_00478FA8), caster->pos, 1.0f);
}

#endif

void soundStopSound(int id);

// Stops the cast sound; the light and the spell's list are torn down by the members.
SpellConeOfFrost::~SpellConeOfFrost()
{
    soundStopSound(sound);
}
