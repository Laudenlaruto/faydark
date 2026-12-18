// SpellHarmTouch::attack (unit main/SkillHarmTouch), on its own with stub classes like spellcyclonector.cpp.
#include "list.h"
#include "vec.h"

struct ParticleDef;
struct AnimationState;
struct _modelHeader;
extern ParticleDef harm1;
extern ParticleDef harm2;
extern unsigned int syncRandState;
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
void *blockAlloc(int size);
int modelGetNmShadowPoints(_modelHeader *m);
void modelGetShadowPos(_modelHeader *m, AnimationState *a, Point3 at, short heading, int index, Point3 *out, float *unused, void *mat, float scale);

class GameObject {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x1C];
    short heading;              // 0x38
    char pad3A[0x0A];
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
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual _modelHeader *getModel();   // vtable slot 0x80
};

struct Glow {
    char pad[0x0E];
    short g;
    short pad10;
    short a;
    short pad14;
    short g2;
};

class Creature : public GameObject {
public:
    char pad4C[0x42];
    Glow glow;                  // 0x8E
};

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
    virtual int getDamage(int index, int rank, Creature *c);    // vtable slot 0x68
};

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    short eRand();
};

class SpellHarmTouch : public Spell {
public:
    float timer;                // 0x18
    void attack(GameObject *target, int *minDamage, int *maxDamage);
};

struct LightEffect {
    LightEffect(Point3 pos, float a, float b, float c, float d, float e, float f, float g, float h, float i, float j,
                float k, float l, GameObject *owner = 0, int flag = 0);
};
inline void *operator new(unsigned int size, void *place) throw() { return place; }

#ifdef NONMATCHING
// NONMATCHING draft (not yet compared; transcribed from the m2c draft, the LightEffect arguments are in m2c order):
// lights the caster up, and if the target is a creature (flag 0x20) sprays 101 pairs of particles from random shadow
// points on its model toward it, flashes a light on it and rolls the damage range from the skill.
void SpellHarmTouch::attack(GameObject *target, int *minDamage, int *maxDamage)
{
    float t = timer < 1.0f ? timer : 1.0f;
    caster->glow.a = 0x71;
    caster->glow.g = (int)(t * 128.0f);
    caster->glow.g2 = (int)(t * 128.0f);
    if (target->flags & 0x20) {
        for (int i = 0x65; i >= 0; i--) {
            int n = eRand() % modelGetNmShadowPoints(target->getModel());
            Point3 at;
            Point3 dir;
            modelGetShadowPos(target->getModel(), 0, target->pos, target->heading, n, &at, 0, 0, 1.0f);
            dir.x = at.x - caster->pos.x;
            dir.y = at.y - caster->pos.y;
            dir.z = 0.0f;
            P_AddParticle(&harm1, &at, &dir, 0.0f);
            P_AddParticle(&harm2, &at, &dir, 0.0f);
        }
        void *mem = blockAlloc(0xBC);
        if (mem) {
            Point3 p;
            p.x = target->pos.x;
            p.y = target->pos.y;
            p.z = target->pos.z + 73.0f;
            new (mem) LightEffect(p, 0, 0, 83.0f, 218.0f, 73.0f, 0, 0, 0, 0, 0, 216.0f, 60.0f);
        }
        *minDamage = skill->getDamage(0, rank, caster);
        *maxDamage = *minDamage + (int)((float)eRand() * 0.0000152587890625f);
        delete this;
    }
}
#endif
