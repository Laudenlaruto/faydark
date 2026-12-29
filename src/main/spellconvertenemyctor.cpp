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
    Spell(int r, Creature *c, Skill *s)
    {
        rank = r;
        caster = c;
        skill = s;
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
    int particles[20];          // 0x20: one particle system per victim
    unsigned short f70;         // spin angle
    float f74;                  // time since the last roll
    SpellConvertEnemy(int rank, Creature *c, Skill *skill);
    virtual ~SpellConvertEnemy();
    virtual void run(Point3 p, short heading);
};

void objectGetSortedCreatureList(Point3 at, short heading, float range, float cone, ListHead *out, Creature *except);

SpellConvertEnemy::SpellConvertEnemy(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    ListHead found;
    int n = 0;
    f1C = frameNm;
    int max = skill->getRankValue(0, rank);
    f70 = 0;
    f74 = 0;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004861C0, D_00477E08), (GameObject *)caster, 1.0f);
    objectGetSortedCreatureList(caster->pos, caster->heading, 333.0f, 139.0f, &found, 0);
    for (ListNode *node = found.first; node && n < max; node = node->next) {
        Creature *v = (Creature *)node->object;
        if (!(v->flags & 0x01000000) && !isBoss((GameObject *)v) && v->hp <= 0.0f) {
            listOnewayLink(&victims, (ListHead *)v, v);
            particles[n++] = P_CreateParticleSystem();
        }
    }
}

#define MATRIX34_DEFINED        // as in math3d.h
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

// The particles of the unit.
#include "particle.h"
extern ParticleDef convertP asm("convertP_008D6B90");
ParticleDef convertP(280, 186, 56, 125, 15, 19, 211, 63, 70.0f, 2.0f, 0.4f, 3, 1, 9, 0);
