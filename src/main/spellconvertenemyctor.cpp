// SpellConvertEnemy's constructor (unit main/SkillConvertEnemy), on its own for the same reasons as spelldiseaseshieldctor.cpp.
#include "list.h"
#include "vec.h"

class GameObject;
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
int isBoss(GameObject *o);
int P_CreateParticleSystem();
extern int frameNm;
extern unsigned int syncRandState;
extern char D_004861C0[];       // "fx.lmp"
extern char D_00477E08[];       // the conversion's sound

class Creature {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    char pad20[0x18];
    short heading;              // 0x38
    char pad3A[0x66];
    long long status;           // 0xA0
    char padA8[4];
    int type;                   // 0xAC
    char padB0[0x2BC];
    float hp;                   // 0x36C
    void charm(int duration);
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
};
inline Spell::~Spell() {}

class SpellConvertEnemy : public Spell {
public:
    ListHead victims;           // 0x18
    int f1C;                    // frame the cast began
    int particles[28];          // 0x20: one particle system per victim
    unsigned short f70;         // spin angle
    float f74;                  // time since the last roll
    SpellConvertEnemy(int rank, Creature *c, Skill *skill);
    virtual ~SpellConvertEnemy();
    virtual void run(Point3 p, short heading);
};

void objectGetSortedCreatureList(Point3 at, short heading, float range, float cone, ListHead *out, Creature *except);

#ifdef NONMATCHING
// NONMATCHING (85/123 aligned, size 0x1ec vs 0x1e4: the Spell base stores and the victims-list init are scheduled
// differently): picks up to getRankValue(0) living, non-boss creatures in range that are not
// flagged 0x01000000, links them and starts a particle system for each.
SpellConvertEnemy::SpellConvertEnemy(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    ListHead found;
    int n = 0;
    found.first = 0;
    f1C = frameNm;
    int max = skill->getRankValue(0, rank);
    f70 = 0;
    f74 = 0;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004861C0, D_00477E08), (GameObject *)caster, 1.0f);
    objectGetSortedCreatureList(caster->pos, caster->heading, 333.0f, 139.0f, &found, 0);
    ListNode *node = found.first;
    int *slot = particles;
    if (node && max > 0) {
        do {
            Creature *v = (Creature *)node->object;
            if (!(v->flags & 0x01000000) && isBoss((GameObject *)v) == 0 && v->hp <= 0.0f) {
                n++;
                listOnewayLink(&victims, 0, v);
                *slot = P_CreateParticleSystem();
                slot++;
            }
            node = node->next;
        } while (node && n < max);
    }
    listDestroy(&found);
}
#endif

struct Matrix34 {
    float m[12];
};
struct ParticleDef;
struct FlyingText {
    FlyingText(Point3 pos, char *str, int a, int b, int c, int d, unsigned short *wstr);
};
extern ParticleDef convertP_008D6B90;
extern char D_004861C8[];
extern char D_004861D0[];
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void *blockAlloc(int size);
float icos(int a);
float isin(int a);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

#ifdef NONMATCHING
// NONMATCHING draft of run (110/298 aligned, size 0x4a8 vs retail 0x3c4; transcribed from the m2c draft, the
// Creature::charm argument and the FlyingText argument order are guesses):
// every 8th-of-a-second tick the spell rolls each victim against the rank's chance and charms it or floats a resist
// text; in between it spins a particle ring around each victim.
void SpellConvertEnemy::run(Point3 p, short heading)
{
    int roll;
    int pct = 0;
    int dur = skill->getRankValue(1, rank) * 0x3C;
    f70 += 0x172D;
    f74 += 0.1218982488f;
    Point3 dir;
    dir.x = icos(f70) * 0.5f;
    dir.y = isin(f70) * 0.5f;
    dir.z = 0.0f;
    dir.z *= 0.5f;
    roll = f74 > 4.0f;
    if (roll)
        pct = skill->getRankValue(2, rank);
    ListNode *n = victims.first;
    int *slot = particles;
    for (; n; n = n->next) {
        Creature *v = (Creature *)n->object;
        if (!v)
            continue;
        if (roll) {
            if (v->type != 0x10) {
                int chance = pct;
                int boss = 0;
                if (v->radius > 20.0f) {
                    boss = 1;
                    chance = (int)((float)pct * 0.5f);
                }
                syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
                if ((syncRandState >> 16) % 100 + 1 < chance) {
                    v->status |= 0x400000;
                    v->hp = dur * 0.01666666567f;
                    v->charm(dur);
                } else if (boss) {
                    void *mem = blockAlloc(0x98);
                    if (mem)
                        new (mem) FlyingText(v->pos, 0, 0, 0, 0, 0, textGetString(D_004861D0));
                }
            } else {
                void *mem = blockAlloc(0x98);
                if (mem)
                    new (mem) FlyingText(v->pos, 0, 0, 0, 0, 0, textGetString(D_004861C8));
            }
        } else {
            Matrix34 mat;
            matMakeTransYaw(&mat, v->pos, v->heading);
            P_SetParticleSystemMatrix(*slot, &mat);
            Point3 at;
            at.x = dir.x * v->radius;
            at.y = dir.y * v->radius;
            at.z = dir.z * v->radius;
            Point3 vel;
            vel.x = dir.x * 6.849999428f;
            vel.y = dir.y * 6.849999428f;
            vel.z = dir.z * 6.849999428f;
            P_OpenParticleSystem(*slot);
            P_AddParticle(&convertP_008D6B90, &at, &vel, 0.0f);
            P_CloseParticleSystem(*slot);
            slot++;
        }
    }
    if (roll)
        delete this;
}
#endif
