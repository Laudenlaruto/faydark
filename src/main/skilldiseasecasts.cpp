// SkillDiseaseBolt::cast, SkillDiseaseTrail::cast and SkillCharge::cast (units main/SkillDiseaseBolt,
// main/SkillDiseaseTrail, main/SkillCharge), on their own: their spells are not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;

// The caster, as far as these casts touch it (Creature::glow at 0x8C, Creature::flags at 0x0C).
struct CasterView {
    char pad00[0x0C];
    unsigned flags;             // 0x0C
    char pad10[0x7C];
    short r, g, b, a, r2, g2, b2, pad;  // 0x8C
    char pad9C[0x578 - 0x9C];
    int action;
};

class DiseaseBolt {
public:
    DiseaseBolt(short heading, int rank, Point3 at, GameObject *caster, Skill *skill);
};

class SpellDiseaseTrail {
public:
    SpellDiseaseTrail(Point3 at, int rank, Creature *caster, Skill *skill);
};

class SpellCharge {
public:
    SpellCharge(int rank, Creature *caster, Skill *skill);
};

class SpellDiseaseShield {
public:
    SpellDiseaseShield(int rank, Creature *caster, Skill *skill);
};

int SkillDiseaseShield::cast(int rank, Creature *c, Point3 at, short heading)
{
    CasterView *v = (CasterView *)c;
    v->r2 = -100;
    v->g2 = -100;
    v->b2 = -100;
    v->pad = 0;
    SpellDiseaseShield *s = (SpellDiseaseShield *)blockAlloc(0x1B0);
    if (s != 0)
        new (s) SpellDiseaseShield(rank, c, this);
    return (int)s;
}

// Turns the caster's glow to a sickly dark and starts the bolt; the caller gets no handle back.
int SkillDiseaseBolt::cast(int rank, Creature *c, Point3 at, short heading)
{
    CasterView *v = (CasterView *)c;
    v->r2 = -100;
    v->g2 = -100;
    v->b2 = -100;
    v->pad = 0;
    DiseaseBolt *s = (DiseaseBolt *)blockAlloc(0x7C);
    if (s != 0)
        new (s) DiseaseBolt(heading, rank, at, (GameObject *)c, this);
    return 0;
}

int SkillDiseaseTrail::cast(int rank, Creature *c, Point3 at, short heading)
{
    CasterView *v = (CasterView *)c;
    v->r2 = -100;
    v->g2 = -100;
    v->b2 = -100;
    v->pad = 0;
    SpellDiseaseTrail *s = (SpellDiseaseTrail *)blockAlloc(0x30);
    if (s != 0)
        new (s) SpellDiseaseTrail(at, rank, c, this);
    return (int)s;
}

int SkillCharge::cast(int rank, Creature *c, Point3 at, short heading)
{
    SpellCharge *s = (SpellCharge *)blockAlloc(0x88);
    SpellCharge *o = s;
    if (s != 0) {
        new (s) SpellCharge(rank, c, this);
        o = s;
    }
    if (o != 0) {
        if (((CasterView *)c)->flags & 64)
            ((CasterView *)c)->action = 9;
    }
    return (int)o;
}
