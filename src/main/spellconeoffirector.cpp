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

#ifdef NONMATCHING
// NONMATCHING: 86/88 aligned, size equal; only the order of the light's float stores differs (retail 0x2C, 0x24, 0x20,
// 0x28, 0x1C). Permuter best score 30 in 240 s.
// An orange light on the caster while the cone burns, and the cast sound (kept past a level change).
SpellConeOfFire::SpellConeOfFire(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    Light *l = &light;
    float zero = 0.0f;
    float inf = 1.0f / zero;
    Point3 lp = c->pos;
    l->castsFloorLight = 0;
    l->pos = lp;
    l->colR = 0xFF;
    l->colG = 0x7D;
    l->worldCol[0] = 0xFF;
    l->worldCol[1] = 0x7D;
    l->worldDirW = 0.6009999514f;
    l->worldDirZ = inf;
    l->radius = zero;
    l->worldRadius = zero;
    l->intensity = inf;
    l->f10 = 0x42;
    l->worldCol[3] = 0x42;
    l->colB = 0;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_004864A0, D_00479468), caster->pos, 1.0f);
    soundMakePersistant(sound);
}
#endif
