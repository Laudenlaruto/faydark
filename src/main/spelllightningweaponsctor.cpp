// SpellLightningWeapons::SpellLightningWeapons (unit main/SkillLightningWeapons), on its own: the skill virtuals and the
// spell's layout are declared by what is used (same arrangement as spellancestralcallctor.cpp).
#include "list.h"
#include "item.h"

void *blockAlloc(int size);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
class GameObject;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern char D_00486370[];   // "fx.lmp"
extern char D_00478AF8[];   // the spell's sound
extern unsigned int syncRandState;
extern int frameNm;

struct PlayerGold {
    char pad00[0x55C8];
    item::description *weaponSets[4];   // 0x55C8
    char pad55D8[0x5C14 - 0x55D8];
    signed char weaponSet;              // 0x5C14
    char pad5C15[0x5DB0 - 0x5C15];
};
extern PlayerGold player[];

class LightEffect {
public:
    LightEffect(Point3 pos, float a, float b, float c, float d, float e, float f, float g, float h, float i,
                float j, float k, float l, GameObject *owner = 0, int flag = 0);
    void *operator new(unsigned int size) { return blockAlloc(0xBC); }
};

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x94 - 0x1C];
    short glowR2;               // 0x94
    short glowG2;               // 0x96
    short glowB2;               // 0x98
    short glowPad;              // 0x9A
    char pad9C[0x3C0 - 0x9C];
    int slot;                   // 0x3C0
};

// The player skill, as far as a spell reads it: the vptr sits at 0x60.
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
    Spell(int r, Creature *c, Skill *s)
    {
        rank = r;
        skill = s;
        list04.first = 0;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellLightningWeapons : public Spell {
public:
    int f18;                    // 0x18: the frame the spell ends on
    int f1C;                    // 0x1C: radius the players are shocked in
    float f20;                  // 0x20: the frame the caster stops shocking on
    SpellLightningWeapons(int rank, Creature *caster, Skill *skill);
    virtual ~SpellLightningWeapons();
    virtual void run(Point3 p, short heading);
    // Gives a weapon a lightning attribute (power and its length), unless it has one already.
    void addBonus(item::description *it, int power, int length)
    {
        if (!it)
            return;
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == 0x18) {
                if (it->attributes[i].value != 0)
                    return;
                break;
            }
        }
        float x = (float)power;
        float y = x + x * 0.1999999881f;
        short v = (short)(float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == -1 || it->attributes[i].type == 0x18) {
                it->attributes[i].type = 0x18;
                it->attributes[i].v1 = v;
                it->attributes[i].v2 = length;
                it->attributes[i].value = power;
                break;
            }
        }
    }
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 147/312 aligned, size 0x4e0 vs 0x498 (the attribute helper is inlined twice with a different
// rounding sequence). The spell lasts a number of seconds; its rank's bonus goes onto the weapons the caster holds,
// and the caster glows blue.
SpellLightningWeapons::SpellLightningWeapons(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    f18 = frameNm + skill->getRankValue(1, rank) * 0x3C;
    f1C = skill->getRankValue(2, rank) * 12;
    f20 = (float)frameNm + 29.99987793f;
    PlayerGold *pg = &player[caster->slot];
    item::description *second = pg->weaponSets[2];
    item::description *first = pg->weaponSets[pg->weaponSet];
    int power = skill->getRankValue(0, rank);
    int length = skill->getRankValue(1, rank) * 0x3C;
    addBonus(first, power, length);
    addBonus(second, power, length);
    new LightEffect(caster->pos, 111.0f, 112.0f, 154.0f, 255.0f, 33.0f, 30.0f, 54.0f, 205.0f, 110.0f, 0.0f, 0.6000009775f,
                    0.4999979734f, 0, 0);
    caster->glowR2 = 0x6F;
    caster->glowPad = 0x1E;
    caster->glowG2 = 0x70;
    caster->glowB2 = 0x9A;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486370, D_00478AF8), caster->pos, 1.0f);
}
#endif
