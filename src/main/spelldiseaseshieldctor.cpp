// SpellDiseaseShield's constructor (unit main/SkillDiseaseShield), on its own for the same reasons as spellholyshieldctor.cpp.
#include "list.h"
#include "item.h"

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern int frameNm;
extern unsigned int syncRandState;
extern char D_00486198[];       // "fx.lmp"
extern char D_00477C60[];       // the shield's sound

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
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
    virtual void vfn11();
    virtual int getValue(int index, char rank, Creature *c);     // vtable slot 0x68
};

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(int r, Skill *s, Creature *c)
    {
        rank = r;
        list04.first = 0;
        skill = s;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    unsigned eRand();
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellDiseaseShield : public Spell {
public:
    Point3 dirs[16];            // 0x18: where the sparks sit, within the caster's radius
    Point3 vels[16];            // 0xD8
    Point3 at;                  // 0x198
    int frames;                 // 0x1A4
    int f1A8;

    SpellDiseaseShield(int rank, Creature *c, Skill *skill);
    virtual ~SpellDiseaseShield();
    virtual void run(Point3 p, short heading);
    void inSphere(Point3 *v)
    {
        do {
            v->x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v->y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v->z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
    }
};

#ifdef NONMATCHING
// NONMATCHING (164/191 aligned, size 0x2ec vs 0x2fc: only register numbering and the scheduling of the Spell base stores
// differ; retail walks both sphere arrays from one pointer into `dirs`). Sixteen spark directions inside the caster's
// radius, each with a velocity, the cast position, and the expiry frame.
SpellDiseaseShield::SpellDiseaseShield(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    frames = frameNm + s->getValue(2, r, c) * 0x3C;
    f1A8 = skill->getValue(1, rank, caster) * 0xC;
    for (int i = 0; i < 16; i++) {
        Point3 *d = &dirs[i];
        inSphere(d);
        float scale = caster->radius;
        d->z *= scale;
        d->x *= scale;
        d->y *= scale;
        inSphere(&vels[i]);
    }
    at = caster->pos;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486198, D_00477C60), caster->pos, 1.0f);
}
#endif
