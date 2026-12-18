// SkillSummonSkeleton::cast (unit main/SkillSummonSkeleton). Like skillspellruns.cpp it includes creature.h, which owns
// Spell, so the skill and its spell are declared here by what they define.
#include "creature.h"
#include "monsters.h"
#include "player.h"
#include "vec.h"

extern ParticleDef summonskeletonParticle1;
extern ParticleDef summonskeletonParticle2;
extern char *skelightParams[];      // per player: the parameters of the skelight that player summons
extern char D_00486358[];           // "fx.lmp"
extern char D_00478A70[];           // the summoning sound
extern unsigned int eRandState;
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void *lumpFindResource(char *lump, char *name);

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
    int f18;                    // 0x18
    SpellSummonSkeleton(int rank, Creature *c, Skill *skill, Creature *minion);
};

class SkillSummonSkeleton : public Skill {
public:
    Spell *cast(int rank, Creature *c, Point3 at, short heading);
};

inline Point3 randomInSphere()
{
    Point3 dir;
    do {
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        dir.x = (float)(eRandState >> 16) * 0.000015258789f * 2.0f - 1.0f;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        dir.y = (float)(eRandState >> 16) * 0.000015258789f * 2.0f - 1.0f;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        dir.z = (float)(eRandState >> 16) * 0.000015258789f * 2.0f - 1.0f;
    } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
    return dir;
}

#ifdef NONMATCHING
// NONMATCHING: first draft, 127/493 aligned, size 0x714 vs 0x7b4 (the Spell base constructor is called, not inlined, and
// the particle loops are scheduled differently). A shower of particles bursts from the caster's model, then a skelight rises in front of them
// and a spell keeps hold of it.
Spell *SkillSummonSkeleton::cast(int rank, Creature *c, Point3 at, short heading)
{
    c->glow.r2 = -0x80;
    c->glow.g2 = -0x6E;
    c->glow.b2 = -0x80;
    c->glow.pad = 0x1E;
    if (modelGetNmShadowPoints(c->getModel()) != 0) {
        for (int i = 0; i < 0x20; i++) {
            Point3 pos = c->pos;
            modelGetShadowPos(c->getModel(), &c->animation, pos, c->heading, 0x1E, &pos, 0, 0, 1.0f);
            Point3 d = randomInSphere();
            Point3 off = d * 0.2369979918f;
            pos = pos + off;
            Point3 d2 = randomInSphere();
            Point3 vel = d2 * 0.06800499558f;
            P_AddParticle(&summonskeletonParticle1, &pos, &vel, 0.0f);
        }
        for (int i = 0xC7; i >= 0; i--) {
            Point3 pos = c->pos;
            Point3 target;
            modelGetShadowPos(c->getModel(), &c->animation, pos, c->heading, 0x1E, &target, 0, 0, 1.0f);
            Point3 vel = (target - pos) * -2.000437975f;
            P_AddParticle(&summonskeletonParticle2, &pos, &vel, 0.0f);
        }
    }
    Point3 where = at;
    where.x += icos(heading) * 36.0f;
    where.y += isin(heading) * 36.0f;
    where.z = worldFindHeight(world, where, 12.0f);
    int minions = getRankValue(0, rank);
    char **params = 0;
    if (c->flags & 0x40) {
        if ((unsigned)((Player *)c)->slot < 4)
            params = &skelightParams[((Player *)c)->slot * 2];
    }
    Skelight *s = new (blockAlloc(sizeof(Skelight))) Skelight(where, heading, params, 0, minions);
    if (s) {
        if (rank > 0) {
            s->charmTimer = -1;
            s->flags64 |= 0x400000;
            if (c->flags & 0x40)
                s->f55 = ((Player *)c)->slot;
        }
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486358, D_00478A70), at, 1.0f);
    if (!s)
        return 0;
    return new (blockAlloc(0x1C)) SpellSummonSkeleton(rank, c, this, s);
}
#endif
