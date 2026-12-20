// SkillClericRoot::cast (unit main/SkillClericRoot), laid out like skillrootcast.cpp.
#include "creature.h"
#include "list.h"
#include "vec.h"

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

class SpellClericRoot : public Spell {
public:
    int f18, f1C, length, particles;
    SpellClericRoot(int rank, Creature *c, Skill *skill);
};

class SkillClericRoot : public Skill {
public:
    Spell *cast(int rank, Creature *c, Point3 at, short heading);
};

#ifdef NONMATCHING
// NONMATCHING: 103/116 aligned, size 0x1d0 vs 0x1cc: retail keeps &found in s8 across the loop and the two list cleanups. Roots up to the rank's number of enemies in front of the caster, skipping bosses and
// creatures already flagged 0x01000000.
Spell *SkillClericRoot::cast(int rank, Creature *c, Point3 at, short heading)
{
    int count = 0;
    int r = getRankStat(rank, 0x14);
    int most = getRankValue(0, r);
    ListHead found;
    found.first = 0;
    ListHead unused;
    unused.first = 0;
    objectGetSortedCreatureList(at, heading, 248.0f, 120.0f, &found, 0);
    for (ListNode *n = found.first; n && count < most; n = n->next) {
        Creature *o = (Creature *)n->object;
        if ((!c || c->isEnemy(o)) && !(o->flags & 0x01000000) && !isBoss(o) && o->stateTimer <= 0) {
            o->addSpell(new (blockAlloc(0x28)) SpellClericRoot(r, o, this));
            count++;
        }
    }
    return 0;
}
#endif
