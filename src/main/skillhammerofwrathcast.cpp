// SkillHammerOfWrath::cast (unit main/SkillHammerOfWrath), with local stand-in classes for the objects it creates.
// SpellHammerOfWrath's constructor is inlined into it (its out-of-line copy is in spellhammerofwrathctor.cpp).
#include "vec.h"
#include "list.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

extern unsigned int syncRandState;
class GameObject;
class Creature;

class Skill {
public:
    char pad00[0x60];
};

class SkillHammerOfWrath : public Skill {
public:
    int cast(int rank, Creature *c, Point3 at, short heading);
};

class GlowingShaft {
public:
    GlowingShaft(Point3 pos, int life, int a, int b, int c);
};

class LightEffect {
public:
    LightEffect(Point3 pos, float a, float b, float c, float d, float e, float f, float g, float h, float i,
                float j, float k, float l, GameObject *owner = 0, int flag = 0);
};

class HammerOfWrath {
public:
    HammerOfWrath(Point3 pos, short heading, GameObject *caster, int rank, Skill *skill);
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

class SpellHammerOfWrath : public Spell {
public:
    ListHead victims;           // 0x18
    SpellHammerOfWrath(int r, Creature *c, Skill *s, GameObject *target) : Spell(r, c, s)
    {
        ListHead *v = &victims;
        v->first = 0;
        if (target)
            listOnewayLink(v, (ListHead *)target, target);
    }
    virtual void run(Point3 p, short heading);
};

// The caster as far as the cast sees it: its position and glow colours.
class WrathCaster {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x8C - 0x1C];
    struct { short r, g, b, a, r2, g2, b2, pad; } glow; // 0x8C
};

// Flashes the caster gold, drops a shaft of light and a light, and sends a hammer down.
int SkillHammerOfWrath::cast(int rank, Creature *c, Point3 at, short heading)
{
    WrathCaster *who = (WrathCaster *)c;
    who->glow.r = who->glow.r2 = -100;
    who->glow.g = who->glow.g2 = -100;
    who->glow.b = who->glow.b2 = -100;
    who->glow.a = who->glow.pad = 0;
    new (blockAlloc(0x5C)) GlowingShaft(at, 0x5A, 0x56, 0x7E, 0xFA);
    new (blockAlloc(0xBC)) LightEffect(at + Point3(0.0f, 0.0f, 36.0f), 0.0f, 155.0f, 255.0f, -96.0f, 0.0f, 0.0f, 0.0f,
                                       0.0f, 180.0f, 144.0f, 0.0f, 1.0f, 0, 0);
    HammerOfWrath *h = new (blockAlloc(0xE8)) HammerOfWrath(at + Point3(0.0f, 0.0f, 60.0f), heading, (GameObject *)c, rank, this);
    if (h)
        return (int)new (blockAlloc(0x1C)) SpellHammerOfWrath(rank, c, this, (GameObject *)h);
    return 0;
}
