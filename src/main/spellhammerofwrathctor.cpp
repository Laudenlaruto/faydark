// SpellHammerOfWrath's constructor (unit main/SkillHammerOfWrath), on its own for the same reasons as spelldiseaseeffectctor.cpp.
#include "list.h"
#include "vec.h"

extern unsigned int syncRandState;
class GameObject;
class Creature;

class Skill {
public:
    char pad00[0x60];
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

class SpellHammerOfWrath : public Spell {
public:
    ListHead victims;           // 0x18
    SpellHammerOfWrath(int rank, Creature *c, Skill *skill, GameObject *target);
    virtual void run(Point3 p, short heading);
};

SpellHammerOfWrath::SpellHammerOfWrath(int r, Creature *c, Skill *s, GameObject *target) : Spell(r, s, c)
{
    ListHead *v = &victims;
    v->first = 0;
    if (target)
        listOnewayLink(v, (ListHead *)target, target);
}
