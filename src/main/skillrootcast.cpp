// SkillRoot::cast (unit main/SkillRoot). Like skillsummonskeletoncast.cpp it includes creature.h, which owns Spell, so
// the skill and its spell are declared here by what they define.
#include "creature.h"
#include "list.h"
#include "vec.h"

extern char D_004863C0[];           // "fx.lmp"
extern char D_00478D20[];           // the root sound
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void *lumpFindResource(char *lump, char *name);
void objectGetSortedCreatureList(Point3 at, short heading, float range, float cone, ListHead *out, Creature *except);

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
    virtual void vfn12();
    virtual void vfn13();
    virtual int getRankStat(int index, int rank);       // vtable slot 0x78
};

class SpellRoot : public Spell {
public:
    int f18, f1C, length, particles;
    SpellRoot(int rank, Creature *c, Skill *skill);
};

class SkillRoot : public Skill {
public:
    Spell *cast(int rank, Creature *c, Point3 at, short heading);
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 93/137 aligned, size 0x224 vs 0x1f4. Plays the sound and roots up to the rank's number of enemies in front of
// the caster, skipping bosses and creatures already flagged 0x01000000.
Spell *SkillRoot::cast(int rank, Creature *c, Point3 at, short heading)
{
    int count = 0;
    Point3 here = at;
    int r = getRankStat(0x14, rank);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004863C0, D_00478D20), c, 1.0f);
    int most = getRankValue(0, r);
    ListHead found;
    found.first = 0;
    ListHead unused;
    unused.first = 0;
    objectGetSortedCreatureList(here, heading, 248.0f, 120.0f, &found, 0);
    for (ListNode *n = found.first; n && count < most; n = n->next) {
        Creature *o = (Creature *)n->object;
        if ((!c || c->isEnemy(o)) && !(o->flags & 0x01000000) && !isBoss(o) && o->stateTimer <= 0) {
            o->addSpell(new (blockAlloc(0x28)) SpellRoot(r, o, this));
            count++;
        }
    }
    listDestroy(&found);
    listDestroy(&unused);
    return 0;
}
#endif
