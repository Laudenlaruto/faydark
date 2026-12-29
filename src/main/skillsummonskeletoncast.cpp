// SkillSummonSkeleton::cast (unit main/SkillSummonSkeleton), on its own. creature.h's Spell has no constructor: retail has it inlined
// here, so the spell is declared under the real name after the headers.
#define Spell CreatureSpell
#include "creature.h"
#include "monsters.h"
#include "player.h"
#undef Spell
#include "vec.h"

extern ParticleDef summonskeletonParticle1;
extern ParticleDef summonskeletonParticle2;
extern char *skelightParams[][2];   // per player: the parameters of the skelight that player summons
extern char D_00486358[];           // "fx.lmp"
extern char D_00478A70[];           // the summoning sound
extern unsigned int eRandState;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void *blockAlloc(int size);

class Spell {
public:
    char spRank;                // 0x00
    ListHead spList;            // 0x04
    Skill *spSkill;             // 0x08
    Creature *spCaster;         // 0x0C
    int spRand;                 // 0x10
    Spell(int r, Creature *c, Skill *s)
    {
        spRank = r;
        spCaster = c;
        spSkill = s;
        spRand = syncRand();
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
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

class SpellSummonSkeleton : public Spell {
public:
    ListHead minion;            // 0x18: the skeleton
    SpellSummonSkeleton(int rank, Creature *c, Skill *skill, Creature *m) : Spell(rank, c, skill)
    {
        if (m)
            listOnewayLink(&minion, (ListHead *)m, m);
    }
    virtual ~SpellSummonSkeleton();
    virtual void run(Point3 p, short heading);
};

class SkillSummonSkeleton : public Skill {
public:
    Spell *cast(int rank, Creature *c, Point3 at, short heading);
};

inline int randomNumber()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

inline Point3 randomPoint()
{
    Point3 p;
    do {
        p.x = randomNumber() * 0.0000152587890625f * 2.0f - 1.0f;
        p.y = randomNumber() * 0.0000152587890625f * 2.0f - 1.0f;
        p.z = randomNumber() * 0.0000152587890625f * 2.0f - 1.0f;
    } while (p.x * p.x + p.y * p.y + p.z * p.z > 1.0f);
    return p;
}

// Particles rise from the points of the caster's model and stream from them to `at`, then a skelight appears in front of `at`, sometimes
// one of the better kind (1). A spell keeps hold of it.
Spell *SkillSummonSkeleton::cast(int rank, Creature *c, Point3 at, short heading)
{
    c->glow.r2 = -0x80;
    c->glow.g2 = -0x6E;
    c->glow.b2 = -0x80;
    c->glow.pad = 0x1E;
    Point3 where, start, vel;
    int points = modelGetNmShadowPoints(c->getModel());
    if (points) {
        for (int i = 0; i < 32; i++) {
            modelGetShadowPos(c->getModel(), &c->animation, c->pos, c->heading, randomNumber() % points, &start, 0, 0, 1.0f);
            start += randomPoint() * 0.236998f;
            vel = randomPoint() * 0.068005f;
            P_AddParticle(&summonskeletonParticle1, &start, &vel, 0.0f);
        }
        for (int i = 0; i < 200; i++) {
            modelGetShadowPos(c->getModel(), &c->animation, c->pos, c->heading, randomNumber() % points, &start, 0, 0, 1.0f);
            vel = at - start;
            vel *= -2.000438f;
            P_AddParticle(&summonskeletonParticle2, &start, &vel, 0.0f);
        }
    }
    where = at;
    where.x += icos(heading) * 36.0f;
    where.y += isin(heading) * 36.0f;
    where.z = worldFindHeight(world, where, 12.0f);
    float roll = syncRand() * 0.0000152587890625f;
    int power = getRankValue(0, rank);
    char **params = 0;
    if ((c->flags & 0x40) && (unsigned)((Player *)c)->slot < 4)
        params = skelightParams[((Player *)c)->slot];
    Skelight *minion;
    if (roll < getRankValue(1, rank) * 0.01f)
        minion = new (blockAlloc(sizeof(Skelight))) Skelight(where, heading, params, 1, power);
    else
        minion = new (blockAlloc(sizeof(Skelight))) Skelight(where, heading, params, 0, power);
    if (minion && rank > 0) {
        minion->flags64 |= 0x400000;
        minion->charmTimer = -1;
        if (c->flags & 0x40)
            minion->f55 = ((Player *)c)->slot;
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486358, D_00478A70), at, 1.0f);
    if (!minion)
        return 0;
    return new (blockAlloc(sizeof(SpellSummonSkeleton))) SpellSummonSkeleton(rank, c, this, minion);
}

// The particles of the unit.
#include "particle.h"
ParticleDef summonskeletonParticle1(22, 21, 6, 200, 20, 19, 6, 0, 100.0f, -3.0f, 0.0f, 1, 0, 4, 0);
ParticleDef summonskeletonParticle2(50, 50, 60, 255, 0, 0, 0, 255, 50.0f, 50.0f, 0.0f, 1, 2, 6, 0);
