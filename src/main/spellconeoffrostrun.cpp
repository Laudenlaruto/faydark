// SpellConeOfFrost::run (unit main/SkillConeOfFrost), on its own: the skill virtuals and the spell's layout are declared
// by what is used (same arrangement as spellconeoffrostctor.cpp).
#include "list.h"
#include "item.h"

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
    int eRand();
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

#ifdef NONMATCHING
// NONMATCHING: first draft, 187/402 aligned, size 0x5D4 vs 0x650; retail keeps the Point3 temporaries and the
// ring-of-particles constants in registers/stack slots differently (not investigated further).
// A spray of frost, puffs and ice shards fans out from p within the rank's angle, a damaging dummy projectile is
// launched every eighth frame, and the light pulses.
void SpellConeOfFrost::run(Point3 p, short heading)
{
    Point3 at = p;
    float spread = (float)(int)((float)skill->getRankValue(2, rank) * 182.0444336f);
    float scale = (float)skill->getRankValue(1, rank) * 0.01f + 1.0f;
    Point3 vel;
    for (int i = 0; i < 15; i++) {
        int ang = heading + (int)(((float)eRand() * 0.000015258789f - 0.5f) * spread);
        short a = ang;
        float speed = (float)eRand() * 0.000015258789f * 74.0f * scale;
        vel.x = icos(a) * speed;
        vel.y = isin(a) * speed;
        vel.z = ((float)eRand() * 0.000015258789f - 0.5f) * 6.0f * scale;
        float t = (float)eRand() * 0.000015258789f;
        Point3 v2;
        v2.x = vel.x * t;
        v2.y = vel.y * t;
        v2.z = vel.z * t;
        Point3 d;
        d.x = v2.x * 0.01666666567f;
        d.y = v2.y * 0.01666666567f;
        d.z = v2.z * 0.01666666567f;
        Point3 np;
        np.x = at.x + d.x;
        np.y = at.y + d.y;
        np.z = at.z + d.z;
        P_AddParticle(&primary, &np, &v2, 0.0f);
    }
    for (int i = 0; i < 6; i++) {
        int ang = heading + (int)(((float)eRand() * 0.000015258789f - 0.5f) * spread);
        short a = ang;
        float speed = (((float)eRand() * 0.000015258789f * 0.1999999881f + 0.8999999762f) * 60.0f) * scale;
        vel.x = icos(a) * speed;
        vel.y = isin(a) * speed;
        vel.z = ((float)eRand() * 0.000015258789f - 0.5f) * 4.0f * scale;
        P_AddParticle(&puff, &at, &vel, 0.0f);
    }
    int frame = frameNm;
    if (eRand() % 5 == 0) {
        for (int i = 0; i < 24; i++) {
            int ang = heading + (int)(((float)eRand() * 0.000015258789f - 0.5f) * spread);
            short a = ang;
            eRand();
            vel.x = icos(a) * 42.0f;
            vel.y = isin(a) * 42.0f;
            vel.z = ((float)eRand() * 0.000015258789f - 0.5f) * 17.0f * scale;
            P_AddParticle(&ice, &at, &vel, 0.0f);
        }
    }
    if ((frame & 7) == 0) {
        short a = heading + (int)(((float)eRand() * 0.000015258789f - 0.5f) * spread);
        vel.x = 2.0f * (icos(a) * 74.0f) * scale;
        vel.y = 2.0f * (isin(a) * 74.0f) * scale;
        vel.z = 0.0f;
        float dmg = (float)skill->getRankValue(0, rank) * 0.1333333254f;
        void *mem = blockAlloc(0x74);
        if (mem)
            new (mem) DummyDamager(at, vel, 0x2D, 10, 0x12, dmg, 0x80C040, caster, 1);
    }
    Light *l = &light;
    float r = (float)((int)(isin(frame * 1000) * 6.0f) + 108);
    l->radius = r;
    l->worldRadius = r;
    float inv = 1.0f / (r * r);
    l->worldDirZ = inv;
    l->intensity = inv;
    lightUpdatePosition(l);
}
#endif
