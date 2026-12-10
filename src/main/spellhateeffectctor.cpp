// SpellHateEffect's constructor (unit main/Innoruuk), on its own: Spell's inlined base constructor is not declared in the
// shared headers in a form that fits (see spellminorhealingctor.cpp).
#include "list.h"
#include "item.h"

extern unsigned int syncRandState;
extern int frameNm;

class Creature;
class GameObject;
class Skill;

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(char r, Skill *s, Creature *c)
    {
        rank = r;
        list04.first = 0;
        skill = s;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(int p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

// The hate spell on a creature: remembers its victim and the object that cast it, and ends after `seconds`.
class SpellHateEffect : public Spell {
public:
    ListHead target;            // 0x18
    ListHead source;            // 0x1C
    int endFrame;               // 0x20
    int seconds;                // 0x24
    int power;                  // 0x28
    Skill *hateSkill;           // 0x2C

    SpellHateEffect(int seconds, int power, Creature *c, GameObject *target, Skill *skill);
    virtual ~SpellHateEffect();
};

#ifdef NONMATCHING
// match.py: 54/66 identical and aligned. Left: retail keeps `sec` in s1 and the caster in s2 (we swap them), which also
// moves the `sw caster,12` / `sw zero,8` pair of the inlined Spell constructor.
SpellHateEffect::SpellHateEffect(int sec, int pow, Creature *c, GameObject *t, Skill *skill) : Spell(pow, 0, c)
{
    ListHead *tl = &target;
    ListHead *sl = &source;
    tl->first = 0;
    sl->first = 0;
    if (t)
        listOnewayLink(tl, (ListHead *)t, t);
    if (c)
        listOnewayLink(sl, (ListHead *)c, c);
    endFrame = frameNm + sec * 60;
    seconds = sec;
    power = pow;
    hateSkill = skill;
}
#endif
