// SpellCharge's constructor and destructor (unit main/SkillCharge), on their own: Spell's inlined base constructor and the
// Light member are declared here as the other standalone spell files do (see spellundeadshield.cpp).
#include "list.h"
#include "item.h"
#include "vec.h"

void blockFree(void *p);
void P_DeleteTrail(int id);
int P_StartTrail(int a, int b, float c, int d, int e, int f, int g, int h);
void P_ExtendTrail(int id, Point3 p);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, class Creature *c, float volume);
float icos(int a);
float isin(int a);
extern int frameNm;
extern unsigned int syncRandState;
extern char D_00486158[];   // "fx.lmp"
extern char D_00477A30[];   // "spel_bw_bull.anm"

// A light, as far as the charge touches it (the shared declaration is in light.h).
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
    Light() {}
};
void lightAdd(Light *l);
void lightDeactivate(Light *l);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
};

class Skill;
struct GameObject;

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(char r, Skill *s, Creature *c)
    {
        rank = r;
        list04.first = 0;
        skill = s;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    unsigned eRand();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellCharge : public Spell {
public:
    char pad18[0x1C - 0x18];
    int trail[10];              // 0x1C
    int frames;                 // 0x44
    int f48;                    // 0x48
    Light light;                // 0x4C
    SpellCharge(int rank, Creature *caster, Skill *skill);
    virtual ~SpellCharge();
    virtual void run(Point3 p, short heading);
    void hitSomething(GameObject *other);
    Point3 randomInSphere()
    {
        Point3 v;
        float len;
        do {
            v.x = (float)eRand() * 1.52587890625e-05f * 2.0f - 1.0f;
            v.y = (float)eRand() * 1.52587890625e-05f * 2.0f - 1.0f;
            v.z = (float)eRand() * 1.52587890625e-05f * 2.0f - 1.0f;
            len = v.x * v.x + v.y * v.y + v.z * v.z;
        } while (len > 1.0f);
        return v;
    }
    void operator delete(void *p) { blockFree(p); }
};

#ifdef NONMATCHING
// NONMATCHING (56/158 aligned): ours is 0x38 bytes short; retail's stack temps, the light store order and the Point3 copies
// around the trail loop (it keeps the direction in a stack Point3) differ.
// A charge: a bright blue light on the caster and ten trails spread in height ahead of them.
SpellCharge::SpellCharge(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    Point3 at = c->pos;
    light.castsFloorLight = 0;
    light.pos = at;
    light.worldDirW = 0.0f;
    light.mode = 0;
    light.worldRadius = 103.0f;
    light.radius = 103.0f;
    light.colR = 0x6C;
    light.colG = 0x66;
    light.colB = 0xD0;
    light.f10 = 0;
    light.worldCol[0] = 0x6C;
    light.worldCol[1] = 0x66;
    light.worldCol[2] = 0xD0;
    light.worldCol[3] = 0;
    light.worldDirZ = 9.425958706e-05f;
    light.intensity = 9.425958706e-05f;
    lightAdd(&light);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486158, D_00477A30), caster, 1.0f);
    frames = frameNm;
    f48 = 0;
    Point3 d;
    d.x = icos(caster->heading) * 10.0f;
    d.y = isin(caster->heading) * 10.0f;
    for (int i = 0; i < 10; i++) {
        trail[i] = P_StartTrail(1, 800, 0.7999999523f, 4, 64, 64, 128, 32);
        Point3 e;
        Point3 q;
        e.x = d.x;
        e.y = d.y;
        e.z = (float)i * 5.999999523f + 12.0f;
        q.x = caster->pos.x + e.x;
        q.y = caster->pos.y + e.y;
        q.z = caster->pos.z + e.z;
        P_ExtendTrail(trail[i], q);
    }
}
#endif

#ifdef NONMATCHING
// NONMATCHING (162/438 aligned, size 0x6d8 vs 0x644, frame 368 vs 384): retail keeps a separate stack Point3 for every
// by-value argument and returned vector, and copies the trail point before passing it; the block order and the second half
// (state 3, hurt, delete) already match. Draft of SpellCharge::run: while the charge is young it extends the ten trails ahead of the caster,
// sprays heat and charge particles off the caster's model and keeps the light on them. Once it is over, a player caster
// that is flagged 0x40 is put into state 3 (2 if the charge never ran) and the spell deletes itself.
struct ParticleDef;
struct _modelHeader;
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *angle, float f);
extern ParticleDef chargeHeat, chargeParticle;
struct AnimationState;
void lightUpdatePosition(Light *l);
int modelGetNmShadowPoints(_modelHeader *m);
struct Matrix33;
void modelGetShadowPos(_modelHeader *m, AnimationState *anim, Point3 at, short heading, int n, Point3 *pos, float *spin,
                       Matrix33 *mat, float scale);

struct GameObjectBase {
    char pad00[0xC];
    unsigned flags;             // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x24 - 0x1C];
    char *res;                  // 0x24
    char pad28[0x38 - 0x28];
    short heading;              // 0x38
    char pad3A[0x48 - 0x3A];
};
struct GameObject : GameObjectBase {
    // GameObject's vtable in order (see creature.h), only as far as the charge uses it.
    virtual ~GameObject();
    virtual void msg_hurt(float damage, GameObject *from, int kind);
    virtual void msg_trigger(int id);
    virtual void msg_run();
    virtual void msg_draw();
    virtual void msg_collision(GameObject *other);
    virtual void msg_route(int restart);
    virtual int msg_load(char *buf);
    virtual int msg_save(char *buf);
    virtual void msg_collisionWorld(Point3 where);
    virtual void msg_moveCollision(GameObject **others);
    virtual void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    virtual int msg_getPokeName(unsigned short *buf, int who);
    virtual void msg_poke(int who);
    virtual GameObject *clone();
    virtual _modelHeader *getModel();
    char pad4C[0x124 - 0x4C];
    char animation[1];          // 0x120
    char pad121[0x19C - 0x121];
    float f19C;
    char pad1A0[0x3C0 - 0x1A0];
    int slot;                   // 0x3C0
    char pad3C4[0x578 - 0x3C4];
    int state;                  // 0x578
};
struct PlayerSlot {
    char pad[0x5C1E];
    signed char animSet;
    char pad2[0x5DB0 - 0x5C1F];
};
extern PlayerSlot player[];
void playerPlaySound(int who, int sound);
struct AnimationHeader;
void animAddOneShot(AnimationState *a, AnimationHeader *h, float fadeIn, float fadeOut, int mode);

void SpellCharge::run(Point3 p, short heading)
{
    if (f48 != 0 || (float)(unsigned)(frameNm - frames) > 45.0f) {
        GameObject *c = (GameObject *)caster;
        if (c->flags & 0x40) {
            if (f48 != 0) {
                c->state = 3;
                c->f19C = 1.0f;
                playerPlaySound(c->slot, 12);
                animAddOneShot((AnimationState *)c->animation,
                               *(AnimationHeader **)(c->res + player[c->slot].animSet * 0x68 + 0x7C), 0.5f, 0.5f, 10);
                c->msg_hurt(2.0f, c, 0);
            } else {
                c->state = 2;
            }
        }
        delete this;
    } else {
        float cx = icos(caster->heading) * 10.0f;
        float cy = isin(caster->heading) * 10.0f;
        for (int i = 0; i < 10; i++) {
            Point3 e;
            e.x = cx;
            e.y = cy;
            e.z = (float)i * 5.999999523f + 12.0f;
            Point3 q;
            q.x = caster->pos.x + e.x;
            q.y = caster->pos.y + e.y;
            q.z = caster->pos.z + e.z;
            P_ExtendTrail(trail[i], q);
        }
        GameObject *c = (GameObject *)caster;
        _modelHeader *model = c->getModel();
        int n = modelGetNmShadowPoints(model);
        for (int i = 0; i < 4; i++) {
            Point3 at;
            modelGetShadowPos(model, (AnimationState *)c->animation, c->pos, c->heading, eRand() % n, &at, 0, 0, 1.0f);
            Point3 r = randomInSphere();
            Point3 v = r * 13.0f;
            P_AddParticle(&chargeHeat, &at, &v, 0.0f);
        }
        for (int i = 0; i < 11; i++) {
            Point3 at;
            modelGetShadowPos(model, (AnimationState *)c->animation, c->pos, c->heading, eRand() % n, &at, 0, 0, 1.0f);
            Point3 r = randomInSphere();
            Point3 v = r * 10.0f;
            P_AddParticle(&chargeParticle, &at, &v, 0.0f);
        }
        Point3 up;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 60.0f;
        light.pos = caster->pos + up;
        lightUpdatePosition(&light);
    }
}

struct SkillBase {
    char pad00[0x60];
};
// The skill's vtable up to getRankValue (slot 0x58); the slots before it are not named here.
struct SkillObj : SkillBase {
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual int getRankValue(int which, int level);
};
int soundPlaySequence(AnimationHeader *h, GameObject *c, float volume);
void gameSetCameraShake(float amount, bool quiet);
void addEffect(int kind, Point3 at);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
int gameAttackResolver(GameObject *victim, GameObject *attacker, float minDamage, float maxDamage, int kind, int a, int b,
                       int flagsArg, item::description *weapon, bool c);
extern char D_00477A48[];
extern ParticleDef chargeHit;

// NONMATCHING (170/441 aligned, size 0x6e4 vs 0x63c; sparks branch exact, target branch's skill vcalls and rand-scale constants differ): the charge's impact. The first hit plays the sound and shakes the camera; on a target it
// hurts it (rank value 0, rolled up to a fifth of... see the rank table), everything in the radius (rank value 2, times 12) takes
// the second rank value, and a ring of hit particles goes off; without a target eight sparks fly about. Then it is spent.
void SpellCharge::hitSomething(GameObject *other)
{
    if (f48 == 0) {
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486158, D_00477A48), caster, 1.0f);
        gameSetCameraShake(10.0f, false);
        if (other == 0) {
            for (int i = 0; i < 8; i++) {
                Point3 at;
                at.x = (caster->pos.x - 6.0f) + (float)(int)(eRand() % 12);
                at.y = (caster->pos.y - 6.0f) + (float)(int)(eRand() % 12);
                at.z = ((caster->pos.z + 36.0f) - 36.0f) + (float)(int)(eRand() % 72);
                addEffect(2, at);
            }
        } else {
            SkillObj *sk = (SkillObj *)skill;
            char r0 = rank;
            int dmg = sk->getRankValue(0, r0);
            int radius = sk->getRankValue(2, r0) * 12;
            GameObject *c = (GameObject *)caster;
            if (other->flags & 0x40) {
                other->msg_hurt(0.0f, c, 0x40000);
            } else {
                float f = (float)dmg;
                gameAttackResolver(other, c, f, f + f * ((float)eRand() * 1.52587890625e-05f) * 1.0f, 100000, 0, 0, 0x8C040, 0,
                                   false);
            }
            if (radius != 0) {
                float r = (float)radius;
                Point3 lo;
                lo.x = c->pos.x - r;
                lo.y = c->pos.y - r;
                lo.z = c->pos.z - r;
                Point3 hi;
                hi.x = c->pos.x + r;
                hi.y = c->pos.y + r;
                hi.z = c->pos.z + r;
                GameObject *list[128];
                objectFindInBox(lo, hi, list, 0x80);
                int splash = sk->getRankValue(1, r0);
                for (int i = 0; list[i] != 0; i++) {
                    GameObject *o = list[i];
                    if (o != c && o != other && !(o->flags & 8)) {
                        if (o->flags & 0x40) {
                            o->msg_hurt(0.0f, c, 0x40000);
                        } else {
                            float f = (float)splash;
                            gameAttackResolver(o, c, f, f + f * ((float)eRand() * 1.52587890625e-05f) * 1.0f, 100000, 0, 0,
                                               0x8C040, 0, false);
                        }
                    }
                }
                for (int a = 0; a <= 0xFFFF; a += 500) {
                    Point3 at;
                    at.x = c->pos.x + icos(a) * r;
                    at.y = c->pos.y + isin(a) * r;
                    at.z = c->pos.z + 5.0f;
                    Point3 v = randomInSphere() * 10.0f;
                    v.z = (float)eRand() * 1.52587890625e-05f * 5.0f + 10.0f;
                    P_AddParticle(&chargeHit, &at, &v, 0.0f);
                    at.x = c->pos.x + icos(a) * r * 0.5f;
                    at.y = c->pos.y + isin(a) * r * 0.5f;
                    P_AddParticle(&chargeHit, &at, &v, 0.0f);
                }
            }
        }
        f48 = 1;
    }
}
#endif

SpellCharge::~SpellCharge()
{
    lightDeactivate(&light);
    for (int i = 0; i < 10; i++)
        P_DeleteTrail(trail[i]);
}
