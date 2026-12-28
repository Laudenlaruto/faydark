// SpellAncestralCall::posInAura (unit main/SkillAncestralCall), on its own: the skill virtuals and the spell's layout are
// declared by what is used (same arrangement as spellundeadshield.cpp).
#include "list.h"
#include "item.h"
#include "vec.h"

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
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};

class SpellAncestralCall : public Spell {
public:
    int posInAura(Point3 *p, float *boost, float *unused);
};

float sqrtf(float x);

inline float distance(const Point3 *a, const Point3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// Whether a point is within the reach of the call; fills in what it adds to the damage and the second value, as fractions.
int SpellAncestralCall::posInAura(Point3 *p, float *boost, float *unused)
{
    int reach = skill->getRankValue(3, rank) * 12;
    if (distance(p, &caster->pos) <= reach) {
        if (boost)
            *boost = skill->getRankValue(0, rank) * 0.01f;
        if (unused)
            *unused = skill->getRankValue(1, rank) * 0.01f;
        return 1;
    }
    return 0;
}
