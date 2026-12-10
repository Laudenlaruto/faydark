// SpellMinorHealing's constructor (unit main/SkillMinorHealing), on its own: Spell's inlined base constructor and the
// Skill virtuals are not declared in the shared headers in a form that fits (see spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
class GameObject;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
extern unsigned int syncRandState;
extern char D_00486328[];
extern char D_00478820[];
extern const float D_00482AEC;
extern const float D_00482AF0;

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
};

class GlowingShaft {
public:
    GlowingShaft(Point3 pos, int life, int a, int b, int c);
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

class Player {
public:
    char pad00[0x3C0];
    int slot;                   // 0x3C0
};

struct PlayerSlot {
    char pad00[0xB0];
    float hp;                   // 0xB0
    char pad[0x5DB0 - 0xB4];
};
extern PlayerSlot player[];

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

class SpellMinorHealing : public Spell {
public:
    Player *target;             // 0x18
    float age;                  // 0x1C
    float healPerFrame;         // 0x20

    SpellMinorHealing(int rank, Creature *c, Skill *skill);
    virtual ~SpellMinorHealing();
};

#ifdef NONMATCHING
// 82/85 aligned, same size: only the float registers of the last expression differ (retail converts the rank value into
// $f2 and loads D_00482AEC into $f3; here they are the other way round). Rewriting the product (temporary, commuted
// factors) gives 73/85 and 81/85.
SpellMinorHealing::SpellMinorHealing(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486328, D_00478820), (GameObject *)caster, 1.0f);
    target = (Player *)c;
    new (blockAlloc(0x5C)) GlowingShaft(caster->pos, 0x5A, 0xFA, 200, 100);
    age = 0;
    healPerFrame = player[target->slot].hp * D_00482AEC * (skill->getRankValue(0, rank) * D_00482AF0);
}
#endif
