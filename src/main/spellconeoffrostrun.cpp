// SpellConeOfFrost::run (unit main/SkillConeOfFrost), on its own: the skill virtuals and the spell's layout are declared
// by what is used (same arrangement as spellconeoffrostctor.cpp).
#include "list.h"
#include "item.h"
#include "vec.h"

struct ParticleDef;
void P_AddParticle(ParticleDef *def, Point3 *at, Point3 *vel, float f);
void *blockAlloc(int size);
void blockFree(void *p);
inline void *operator new(unsigned int size, void *place) throw() { return place; }
float icos(int a);
float isin(int a);
extern int frameNm;
extern ParticleDef primary;
extern ParticleDef puff;
extern ParticleDef ice;

struct Light {
    Light *next;                // 0x00
    Light *prev;                // 0x04
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;                 // 0x0C
    short colB;                 // 0x0E
    short colA;                  // 0x10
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
void lightUpdatePosition(Light *l);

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
    unsigned int eRand();
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};

class DummyDamager {
public:
    DummyDamager(Point3 pos, Point3 vel, int a, int radius, int flags, float f, int c, Creature *owner, short s);
};

class SpellConeOfFrost : public Spell {
public:
    Light light;                // 0x18
    int sound;                  // 0x54: the cast sound
    void operator delete(void *p) { blockFree(p); }
    virtual ~SpellConeOfFrost();
    virtual void run(Point3 p, short heading);
};

template <class T> inline float randf(T *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// A spray of frost, puffs and ice shards fans out from p within the rank's angle, a damaging dummy projectile is
// launched every eighth frame, and the light pulses.
void SpellConeOfFrost::run(Point3 p, short heading)
{
    int spread = (int)(skill->getRankValue(2, rank) * 182.04444f);
    float scale = skill->getRankValue(1, rank) * 0.01f + 1.0f;
    Point3 vel, start;
    short a;
    float speed;
    for (int i = 0; i < 15; i++) {
        a = heading + (int)((randf(this) - 0.5f) * spread);
        speed = randf(this) * 74.0f * scale;
        vel.x = icos(a) * speed;
        vel.y = isin(a) * speed;
        vel.z = (randf(this) - 0.5f) * 6.0f * scale;
        start = p + vel * randf(this) * 0.016666666f;
        P_AddParticle(&primary, &p, &vel, 0.0f);
    }
    int wide = (int)(spread * 0.999977f);
    for (int i = 0; i < 6; i++) {
        a = heading + (int)((randf(this) - 0.5f) * wide);
        speed = (randf(this) * 0.2f + 0.9f) * 60.0f * scale;
        vel.x = icos(a) * speed;
        vel.y = isin(a) * speed;
        vel.z = (randf(this) - 0.5f) * 4.0f * scale;
        P_AddParticle(&puff, &p, &vel, 0.0f);
    }
    wide = (int)(spread * 1.748988f);
    if (eRand() % 5 == 0) {
        for (int i = 0; i < 24; i++) {
            a = heading + (int)((randf(this) - 0.5f) * wide);
            eRand();
            vel.x = icos(a) * 42.0f;
            vel.y = isin(a) * 42.0f;
            vel.z = (randf(this) - 0.5f) * 17.0f * scale;
            P_AddParticle(&ice, &p, &vel, 0.0f);
        }
    }
    if ((frameNm & 7) == 0) {
        a = heading + (int)((randf(this) - 0.5f) * spread);
        vel.x = icos(a) * 74.0f * 2.0f * scale;
        vel.y = isin(a) * 74.0f * 2.0f * scale;
        vel.z = 0.0f;
        float damage = skill->getRankValue(0, rank) * 0.13333333f;
        new (blockAlloc(0x74)) DummyDamager(p, vel, 0x2D, 10, 0x12, damage, 0x80C040, caster, 1);
    }
    lightSetRadius(&light, (int)(isin(frameNm * 1000) * 6.0f) + 108);
    lightUpdatePosition(&light);
}
