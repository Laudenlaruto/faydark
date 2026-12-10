// SkillConvertEnemy::cast (main/SkillConvertEnemy), with local stand-in classes so skill.h is left alone.
#include "vec.h"

struct ListHead;
void listDestroy(ListHead *l);
void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class Creature;
class Skill;
class SpellConvertEnemy {
public:
    SpellConvertEnemy(int rank, Creature *c, Skill *s);
};
struct LocalList {
    int v;
    LocalList() { v = 0; }
    ~LocalList() { listDestroy((ListHead *)this); }
};
class Skill {
public:
    char pad[4];
};
class SkillConvertEnemy : public Skill {
public:
    SpellConvertEnemy *cast(int rank, Creature *c, Point3 at, short heading);
};
class SpellConvertUndead {
public:
    SpellConvertUndead(int rank, Creature *c, Skill *s);
};
class SkillConvertUndead : public Skill {
public:
    SpellConvertUndead *cast(int rank, Creature *c, Point3 at, short heading);
};

SpellConvertUndead *SkillConvertUndead::cast(int rank, Creature *c, Point3 at, short heading)
{
    LocalList list;
    void *mem = blockAlloc(0x78);
    if (mem)
        new (mem) SpellConvertUndead(rank, c, this);
    return (SpellConvertUndead *)mem;
}

SpellConvertEnemy *SkillConvertEnemy::cast(int rank, Creature *c, Point3 at, short heading)
{
    LocalList list;
    void *mem = blockAlloc(0x78);
    if (mem)
        new (mem) SpellConvertEnemy(rank, c, this);
    return (SpellConvertEnemy *)mem;
}
