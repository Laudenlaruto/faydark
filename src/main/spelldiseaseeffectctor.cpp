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

#ifdef NONMATCHING
// NONMATCHING draft (not yet compared): like SpellDiseaseShield's constructor, with the target linked into the victims
// list and no skill on the Spell base.
SpellDiseaseEffect::SpellDiseaseEffect(int seconds, int r, Creature *c, GameObject *target, Skill *skill) : Spell(r, 0, c)
{
    if (target)
        listOnewayLink(&victims, (ListHead *)target, target);
    f1A4 = seconds;
    f1A0 = frameNm + seconds * 0x3C;
    f19C = c;
    for (int i = 0; i < 16; i++) {
        Point3 *d = &dirs[i];
        inSphere(d);
        float scale = caster->radius;
        d->z *= scale;
        d->x *= scale;
        d->y *= scale;
        inSphere(&vels[i]);
    }
    f1AC = skill;
    f1A8 = r;
}
#endif

#ifdef NONMATCHING
// NONMATCHING skeleton of run (not yet compared; the sparks' spring loop is written, the tail that tints the caster, the
// every-30th-frame damage tick and the expiry branch with its checkIfSpellIsRunning/addSpell recast are still to
// transcribe from the m2c draft): while the effect lasts, each of the sixteen sparks gets a random kick, is pulled
// back when it strays beyond twice the caster's radius, and is drawn as a sprite.
struct _texture;
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int mode);

void SpellDiseaseEffect::run(Point3 p, short heading)
{
    if (frameNm < f1A0) {
        for (int i = 0; i < 16; i++) {
            Point3 kick;
            inSphere(&kick);
            kick.x *= 1.5f;
            kick.y *= 1.5f;
            kick.z *= 1.5f;
            float lim = 2.0f * f19C->radius;
            Point3 *d = &dirs[i];
            Point3 *v = &vels[i];
            if (lim * lim * 0.8333299756f < d->x * d->x + d->y * d->y + d->z * d->z) {
                kick.x += d->x * -0.01999999955f;
                kick.y += d->y * -0.01999999955f;
                kick.z += d->z * -0.01999999955f;
            }
            v->x = (v->x + kick.x) * 0.7999999523f;
            v->y = (v->y + kick.y) * 0.7999999523f;
            v->z = (v->z + kick.z) * 0.7999999523f;
            d->x += v->x;
            d->y += v->y;
            d->z += v->z;
            Point3 at;
            at.x = d->x + p.x;
            at.y = d->y + p.y;
            at.z = d->z + p.z;
            P_FaceSprite(at, 30.0f, 400.0f, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
#endif
