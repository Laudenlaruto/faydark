// SpellCyclone's constructor (unit main/SkillCyclone), on its own for the same reasons as spellconvertenemyctor.cpp.
#include "list.h"
#include "vec.h"

class GameObject;
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
struct AnimationState;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void animAdd(AnimationState *a, AnimationHeader *h, int mode);
void playerPlaySound(int player, int sound);
void objectGetListInRadius(Point3 at, short r, float range, ListHead *out);
extern int frameNm;
extern unsigned int syncRandState;
extern char D_00486210[];       // "fx.lmp"
extern char D_00477F50[];       // "cyclone1.anm"
extern char D_00477F60[];       // "spel_bw_cyclone.anm"

struct Light {
    Light *next;
    Light *prev;
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;
    short colB;
    short f10;
    unsigned short worldCol[4]; // 0x12
    char pad1A[2];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C
    float x, y, z;
};
void lightAdd(Light *l);

struct CycloneAnim {
    char pad00[4];
    float f04;                  // length
    char pad08[0x0C];
    float f14;                  // speed
    int f18;                    // loop flag
};

class Creature {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[8];
    char **lump;                // 0x24
    char pad28[0x10];
    short heading;              // 0x38
    char pad3A[0xE6];
    AnimationState *anim;       // 0x120 (embedded in the real class)
    char pad124[0x29C];
    int player;                 // 0x3C0
    char pad3C4[0x1B4];
    int state;                  // 0x578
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
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
    short eRand();
};
inline Spell::~Spell() {}

class SpellCyclone : public Spell {
public:
    ListHead victims;           // 0x18
    Light light;                // 0x1C
    Point3 f4C;                 // where it was cast
    int f58;                    // frame the cast began
    int f5C;
    int f60;
    short f64;
    short f66;
    float f68;                  // lifetime in seconds
    Point3 f6C;
    CycloneAnim *f78;
    SpellCyclone(int rank, Creature *c, Skill *skill);
    virtual ~SpellCyclone();
    virtual void run(Point3 p, short heading);
    void runEffect(Point3 at);
};

#ifdef NONMATCHING
// NONMATCHING draft of the constructor (transcribed from the m2c draft): a brown light on the caster, the cyclone
// animation played on it for getRankValue(1) seconds, and (unless the caster is flagged 0x20000) every creature in a
// 480-unit radius is linked as a victim.
SpellCyclone::SpellCyclone(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    f4C = c->pos;
    light.mode = 0;
    light.worldRadius = 36.0f;
    light.worldDirZ = 0.0007716048858f;
    light.radius = 36.0f;
    light.intensity = 0.0007716048858f;
    light.worldCol[0] = 0x9E;
    light.colR = 0x9E;
    light.worldCol[1] = 0x6F;
    light.colG = 0x6F;
    light.worldCol[2] = 0x43;
    light.colB = 0x43;
    light.worldDirW = 0;
    light.f10 = 0;
    light.worldCol[3] = 0;
    light.castsFloorLight = 0;
    lightAdd(&light);
    c->state = 6;
    f58 = frameNm;
    f78 = (CycloneAnim *)lumpFindResource(*c->lump, D_00477F50);
    f68 = f78->f04 * 0.01666666567f * skill->getRankValue(1, rank);
    f78->f18 = 1;
    f78->f14 = 0.04999999702f;
    animAdd(c->anim, (AnimationHeader *)f78, 0x23);
    f5C = 0;
    f60 = 0;
    f64 = eRand();
    f66 = eRand();
    f6C = c->pos;
    if (!(caster->flags & 0x20000)) {
        ListHead found;
        playerPlaySound(c->player, 10);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486210, D_00477F60), (GameObject *)c, 1.0f);
        found.first = 0;
        objectGetListInRadius(c->pos, c->heading, 480.0f, &found);
        for (ListNode *n = found.first; n; n = n->next)
            listOnewayLink(&victims, (ListHead *)n->object, n->object);
        listDestroy(&found);
    }
}
#endif

struct ParticleDef;
extern ParticleDef swirlParticle;
extern ParticleDef spark;
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
void evalHermite3D(float t, Point3 *p0, Point3 *p1, Point3 *m0, Point3 *m1, Point3 *out);
void lightUpdatePosition(Light *l);
float icos(int a);
float isin(int a);

#ifdef NONMATCHING
// NONMATCHING draft of runEffect (transcribed from the m2c draft, not yet compared): the light pulses with the frame
// counter and sits 17 units above the caster; a Hermite curve between two orbiting points (spun by f64 and f66)
// is walked in 0.014 steps, a swirl particle each, and every third frame a spark rises from the base.
void SpellCyclone::runEffect(Point3 at)
{
    float t = 0.0f;
    Point3 m0;
    Point3 m1;
    Point3 p0;
    Point3 p1;
    Point3 cur;
    Point3 prev;
    Point3 off;
    Point3 vel;
    m0.z = 1.0f;
    m0.x = 0.0f;
    m0.y = 0.0f;
    f4C = at;
    f4C.z += 17.0f;
    lightUpdatePosition(&light);
    light.radius = icos((short)frameNm) * 90.0f + 36.0f;
    light.worldRadius = light.radius;
    light.intensity = 1.0f / (light.radius * light.radius);
    light.worldDirZ = light.intensity;
    f64 += 0x6F5;
    p0.x = icos(f64) * 3.0f + f6C.x;
    p0.y = isin(f64) * 3.0f + f6C.y;
    p0.z = 0.0f + f6C.z;
    f66 += 0x2E7;
    p1.x = icos(f66) * 31.0f + f6C.x;
    p1.y = isin(f66) * 31.0f + f6C.y;
    p1.z = 90.0f + f6C.z;
    m0.x *= 168.0f;
    m0.y *= 168.0f;
    m0.z *= 168.0f;
    m1.x = icos(f66) * 168.0f;
    m1.y = isin(f66) * 168.0f;
    m1.z = 0.0f * 168.0f;
    prev = p0;
    do {
        float r = t * 28.0f + 3.0f;
        off.x = icos((short)f64 + 0x40400000) * r;
        off.y = isin((short)f64 + 0x40400000) * r;
        off.z = 0.0f;
        evalHermite3D(t, &p0, &p1, &m0, &m1, &cur);
        cur.x += off.x;
        cur.y += off.y;
        cur.z += off.z;
        vel.x = (prev.x - cur.x) * -0.5248779655f;
        vel.y = (prev.y - cur.y) * -0.5248779655f;
        vel.z = (prev.z - cur.z) * -0.5248779655f;
        P_AddParticle(&swirlParticle, &cur, &vel, 0.0f);
        t += 0.0139999995f;
        prev = cur;
    } while (t <= 1.0f);
    if (rank >= 9 && frameNm % 3 == 0) {
        cur = f6C;
        cur.z += 66.0f;
        vel.x = ((float)eRand() * 0.0000152587890625f - 0.5f) * 30.0f;
        vel.y = ((float)eRand() * 0.0000152587890625f - 0.5f) * 30.0f;
        vel.z = (float)eRand() * 0.0000152587890625f * 39.0f;
        P_AddParticle(&spark, &cur, &vel, 0.0f);
    }
}
#endif

#ifdef NONMATCHING
// NONMATCHING skeleton of run (not yet compared; the Player member calls are stand-in free functions, the movement block
// that steers the caster from the pad is left out, see the m2c draft): advances the caster's animation, burns the
// lifetime, ends the spell when the caster's 0x30 state flags clear, and every other 1/60th tick damages creatures within
// 23 units of the cyclone.
int playerAdvanceAnimation(Creature *c, float dt);
void playerAttackEnemy(Creature *c, Creature *target, int a, int b, float dmg);
int netPlayerIsLocal(int player);
extern signed char netForceLocalUpdate;
void SpellCyclone::run(Point3 p, short heading)
{
    int flags = playerAdvanceAnimation(caster, 1.0f);
    if (flags & 1) {
        f68 -= 0.01666666567f;
        float len = f78->f04 * 0.01666666567f;
        f78->f14 += 0.01666666567f;
        if (len < f78->f14)
            f78->f14 -= len;
    }
    if (flags & 4)
        f60 = 1;
    if (!f5C || !f60) {
        runEffect(p);
        if (frameNm % 3 == 0) {
            float dmg = skill->getRankValue(0, rank) * 0.01666666567f;
            for (ListNode *n = victims.first; n; n = n->next) {
                Creature *v = (Creature *)n->object;
                if (v && !(v->flags & 0x01000008)) {
                    float dx = v->pos.x - f6C.x;
                    float dy = v->pos.y - f6C.y;
                    if (dx * dx + dy * dy < 23.0f * 23.0f)
                        playerAttackEnemy(caster, v, 0, 2, dmg);
                }
            }
        }
    }
    if (netPlayerIsLocal(caster->player))
        netForceLocalUpdate = 0x78;
}
#endif
