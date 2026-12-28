// SpellDiseaseEffect's constructor (unit main/SpellDiseaseEffect), on its own for the same reasons as spelldiseaseshieldctor.cpp.
#include "list.h"
#include "vec.h"

extern int frameNm;
extern unsigned int syncRandState;
class GameObject;

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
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
        caster = c;
        skill = s;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    unsigned eRand();
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellDiseaseEffect : public Spell {
public:
    ListHead victims;           // 0x18
    Point3 dirs[16];            // 0x1C
    Point3 vels[16];            // 0xDC
    Creature *f19C;
    int f1A0;                   // frame the effect ends
    int f1A4;                   // duration in seconds
    int f1A8;                   // rank
    Skill *f1AC;

    SpellDiseaseEffect(int seconds, int rank, Creature *c, GameObject *target, Skill *skill);
    virtual ~SpellDiseaseEffect();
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

SpellDiseaseEffect::SpellDiseaseEffect(int seconds, int r, Creature *c, GameObject *target, Skill *skill) : Spell(r, c, 0)
{
    if (target)
        listOnewayLink(&victims, (ListHead *)target, target);
    f1A4 = seconds;
    f1A0 = frameNm + seconds * 0x3C;
    f19C = c;
    for (int i = 0; i < 16; i++) {
        inSphere(&dirs[i]);
        Point3 *d = &dirs[i];
        float scale = caster->radius;
        d->x *= scale;
        d->y *= scale;
        d->z *= scale;
        inSphere(&vels[i]);
    }
    f1A8 = r;
    f1AC = skill;
}
