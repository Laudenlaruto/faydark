// SpellBlessed::~SpellBlessed (unit main/SkillBlessed), on its own: Spell's inlined base destructor is not declared in
// the shared headers in a form that fits (same arrangement as spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);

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
    Light() { mode = 0; castsFloorLight = 0; }
    Light(Point3, short, short, short, short, float, float);    // lightset.h
};
void lightDeactivate(Light *l);

void lightAdd(Light *l);
extern int frameNm;
extern unsigned int syncRandState;

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    float height;               // 0x20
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
    int eRand();
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

struct Orb {
    float angle;
    float dist;
    float height;
};

class SpellBlessed : public Spell {
public:
    Orb orbs[6];                // 0x18
    Point3 dirs[6];             // 0x60
    Point3 casterPos;           // 0xA8
    int expires;                // 0xB4
    char padB8[0xC0 - 0xB8];
    Light light;                // 0xC0
    SpellBlessed(int rank, Creature *caster, Skill *skill);
    virtual ~SpellBlessed();
    void operator delete(void *p) { blockFree(p); }
};

#ifdef NONMATCHING
// NONMATCHING: 93/221 aligned, size 0x37c vs 0x358 (retail keeps this+8 and this+0x10 in stack slots across the loop)
SpellBlessed::SpellBlessed(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    Light *l = &light;
    float one = 1.0f;
    float zero = 0.0f;
    Point3 pt = c->pos;
    casterPos = pt;
    l->castsFloorLight = 0;
    float inf = one / zero;
    l->worldDirZ = inf;
    l->worldDirW = 0.65f;
    l->worldCol[1] = 75;
    l->worldCol[2] = 200;
    l->worldCol[3] = 255;
    l->radius = zero;
    l->worldRadius = zero;
    l->intensity = inf;
    l->colR = 75;
    l->colG = 75;
    l->colB = 200;
    l->f10 = 255;
    l->worldCol[0] = 75;
    l->mode = 0;
    lightAdd(l);
    rank = r;
    caster = c;
    skill = s;
    expires = frameNm + skill->getRankValue(1, rank) * 60;
    int ang = 0;
    for (int i = 0; i < 6; i++) {
        orbs[i].angle = (float)ang;
        orbs[i].dist = 2.0f * ((float)eRand() * 0.0000152587890625f * caster->radius);
        float h = caster->height * 0.5f;
        orbs[i].height = h + (float)eRand() * 0.0000152587890625f * (caster->height * 0.5f);
        Point3 *v = &dirs[i];
        do {
            v->x = 2.0f * ((float)eRand() * 0.0000152587890625f) - 1.0f;
            v->y = 2.0f * ((float)eRand() * 0.0000152587890625f) - 1.0f;
            v->z = 2.0f * ((float)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
        if (!(i & 1))
            v->x -= 160.0f;
        else
            v->x += 160.0f;
        ang += 0x2AAA;
    }
    casterPos = caster->pos;
}
#endif

SpellBlessed::~SpellBlessed()
{
    lightDeactivate(&light);
}
