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
    float grown;                // 0x1AC: ramps up to f1A8 half a unit per frame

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

#ifdef NONMATCHING
// NONMATCHING draft of SpellDiseaseShield::run (98/748 aligned, size 0x810 vs 0xbbc: the every-30th-frame damage tick is
// still an empty stub; the particle and spring loops are transcribed from the m2c draft). Grows the shield, sprays two kinds of particles, springs the sixteen sparks toward
// the caster, and every 30th frame damages enemies in the box around the cast position.
struct ParticleDef;
struct _texture;
class GameObject;
extern ParticleDef diseaseshieldParticle1;
extern ParticleDef diseaseshieldParticle2;
extern char D_00477C78[];
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int mode);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
int gameAttackResolver(GameObject *victim, GameObject *attacker, float minDamage, float maxDamage, int kind, int a, int b,
                       int flagsArg, item::description *weapon, bool c);

void SpellDiseaseShield::run(Point3 p, short heading)
{
    Point3 v;
    Point3 at2;
    if (frameNm < frames) {
        Point3 d = caster->pos;
        d.x -= at.x;
        d.y -= at.y;
        d.z -= at.z;
        Point3 drift;
        drift.x = d.x * 6.0f;
        drift.y = d.y * 6.0f;
        drift.z = d.z * 6.0f;
        at = caster->pos;
        if (grown < (float)f1A8) {
            grown += 0.5f;
        }
        for (int i = 0; i < (int)(grown * 3.14158988f); i++) {
            inSphere(&at2);
            float s = grown * 0.75f;
            at2.z *= 0.4f;
            at2.x *= s;
            at2.y *= s;
            at2.z *= s;
            v = at2;
            if (v.z < 0.0f) {
                v.z = -v.z;
            }
            v.x *= 0.4f;
            v.y *= 0.4f;
            v.z *= 0.4f;
            at2.x += p.x;
            at2.y += p.y;
            at2.z += p.z;
            at2.z -= caster->height * 0.25f;
            v.x += drift.x;
            v.y += drift.y;
            v.z += drift.z;
            P_AddParticle(&diseaseshieldParticle1, &at2, &v, 0.0f);
        }
        for (int i = 0; i < (int)(grown * 3.14158988f); i++) {
            inSphere(&at2);
            float s = grown * 0.33f;
            at2.x *= s;
            at2.y *= s;
            at2.z *= s;
            at2.x += p.x;
            at2.y += p.y;
            at2.z += p.z;
            inSphere(&v);
            v.z *= 0.3f;
            if (v.z < 0.0f) {
                v.z = -v.z;
            }
            v.x *= 14.0f;
            v.y *= 14.0f;
            v.z *= 14.0f;
            v.x += drift.x;
            v.y += drift.y;
            v.z += drift.z;
            P_AddParticle(&diseaseshieldParticle2, &at2, &v, 0.0f);
        }
        for (int i = 0; i < 16; i++) {
            Point3 j;
            inSphere(&j);
            j.x *= 1.5f;
            j.y *= 1.5f;
            j.z *= 1.5f;
            if (grown * grown * 0.8333329558f < dirs[i].x * dirs[i].x + dirs[i].y * dirs[i].y + dirs[i].z * dirs[i].z) {
                j.x += dirs[i].x * -0.02f;
                j.y += dirs[i].y * -0.02f;
                j.z += dirs[i].z * -0.02f;
            }
            vels[i].x = (vels[i].x + j.x) * 0.8f;
            vels[i].y = (vels[i].y + j.y) * 0.8f;
            vels[i].z = (vels[i].z + j.z) * 0.8f;
            dirs[i].x += vels[i].x;
            dirs[i].y += vels[i].y;
            dirs[i].z += vels[i].z;
            Point3 q;
            q.x = dirs[i].x + caster->pos.x;
            q.y = dirs[i].y + caster->pos.y;
            q.z = dirs[i].z + caster->pos.z;
            q.z += caster->height * 0.75f;
            P_FaceSprite(q, 30.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0);
        }
        if (frameNm % 30 == 0) {
            // every 30th frame: enemies inside the box around `p` take a rank-scaled hit (see the m2c draft)
        }
    } else {
        delete this;
    }
}
#endif
