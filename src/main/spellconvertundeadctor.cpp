// SpellConvertUndead's constructor (unit main/SkillConvertUndead), on its own for the same reasons as spellconvertenemyctor.cpp.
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
extern char D_004861E8[];       // "fx.lmp"
extern char D_00477EB8[];       // the conversion's sound

class Creature {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x1C];
    short heading;              // 0x38
    char pad3A[0x72];
    int type;                   // 0xAC
    char padB0[0x2BC];
    float hp;                   // 0x36C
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

class SpellConvertUndead : public Spell {
public:
    ListHead victims;           // 0x18
    int particles[20];          // 0x1C: one particle system per victim
    int f6C;                    // frame the cast began
    unsigned short f70;
    float f74;
    SpellConvertUndead(int rank, Creature *c, Skill *skill);
    virtual ~SpellConvertUndead();
    virtual void run(Point3 p, short heading);
};

void objectGetSortedCreatureList(Point3 at, short heading, float range, float cone, ListHead *out, Creature *except);

#ifdef NONMATCHING
// NONMATCHING (90/129 aligned, size 0x204 vs 0x1fc: same Spell base scheduling difference as SpellConvertEnemy's
// constructor): like SpellConvertEnemy's constructor, but only living undead (type 0x10) count.
SpellConvertUndead::SpellConvertUndead(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    ListHead found;
    int n = 0;
    found.first = 0;
    f6C = frameNm;
    int max = skill->getRankValue(0, rank);
    f70 = 0;
    f74 = 0.0f;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004861E8, D_00477EB8), (GameObject *)caster, 1.0f);
    objectGetSortedCreatureList(caster->pos, caster->heading, 329.0f, 120.0f, &found, 0);
    ListNode *node = found.first;
    int *slot = particles;
    if (node && max > 0) {
        do {
            Creature *v = (Creature *)node->object;
            if (!(v->flags & 0x01000000) && isBoss((GameObject *)v) == 0 && v->type == 0x10 && v->hp <= 0.0f) {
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
