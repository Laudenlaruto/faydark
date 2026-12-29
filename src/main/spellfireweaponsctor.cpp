// SpellFireWeapons::SpellFireWeapons (unit main/SkillFireWeapons), on its own: the skill virtuals and the spell's layout
// are declared by what is used (same arrangement as spelllightningweaponsctor.cpp).
#include "list.h"
#include "item.h"

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern char D_00486388[];   // "fx.lmp"
extern char D_00478BC0[];   // the spell's sound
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

struct Light {
    Light *next;                // 0x00
    Light *prev;                // 0x04
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;                 // 0x0C
    short colB;                 // 0x0E
    short f10;                  // 0x10
    unsigned short worldCol[4]; // 0x12
    char pad1A[0x1C - 0x1A];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C
    float x, y, z;                 // 0x30
    int frame;                  // 0x3C
    ~Light();
    Light() { mode = 0; castsFloorLight = 0; }
    Light(Point3, short, short, short, short, float, float);    // lightset.h
};
void lightAdd(Light *l);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x3C0 - 0x1C];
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

inline void setAttribute(item::description *d, int type, int value, int v1, int v2)
{
    for (int i = 0; i < 4; i++) {
        if (d->attributes[i].type == -1 || d->attributes[i].type == type) {
            item::attribute *e = &d->attributes[i];
            d->attributes[i].type = type;
            e->value = value;
            d->attributes[i].v1 = v1;
            d->attributes[i].v2 = v2;
            break;
        }
    }
}
inline int roundInt(float f)
{
    if (f >= 0.0f)
        return (int)(f + 0.5f);
    return (int)(f - 0.5f);
}
class SpellFireWeapons : public Spell {
public:
    int f18;                    // 0x18: the frame the spell ends on
    int f1C;                    // 0x1C: radius the players are affected in
    Light light;                // 0x20
    SpellFireWeapons(int rank, Creature *caster, Skill *skill);
    virtual ~SpellFireWeapons();
    virtual void run(Point3 p, short heading);
    // Gives a weapon a fire attribute (power and its length), unless it has one already.
    void addBonus(item::description *it, int power, int length)
    {
        if (!it)
            return;
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == 0x15) {
                if (it->attributes[i].value != 0)
                    return;
                break;
            }
        }
        float x = (float)power;
        float y = x + x * 0.1999999881f;
        short v = (short)(float)(int)(y >= 0.0f ? y + 0.5f : y - 0.5f);
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == -1 || it->attributes[i].type == 0x15) {
                it->attributes[i].type = 0x15;
                it->attributes[i].v1 = v;
                it->attributes[i].v2 = length;
                it->attributes[i].value = power;
                break;
            }
        }
    }
};

#include "lightset.h"

// Puts fire damage on both weapon sets in use for as long as the spell lasts, with a flash and a glow.
SpellFireWeapons::SpellFireWeapons(int r, Creature *c, Skill *s) : Spell(r, c, s),
      light(c->pos, 255, 128, 0, 0, 0.0f, 0.649999f)
{
    rank = r;
    caster = c;
    skill = s;
    f18 = frameNm + skill->getRankValue(1, rank) * 60;
    f1C = skill->getRankValue(2, rank) * 12;
    light.frame = frameNm;
    PlayerGold *pg = &player[caster->slot];
    item::description *second = pg->weaponSets[2];
    item::description *first = pg->weaponSets[pg->weaponSet];
    int power = skill->getRankValue(0, rank);
    int length = skill->getRankValue(1, rank) * 60;
    if (first && !getAttribute(first, 0x15))
        setAttribute(first, 0x15, power, roundInt((float)power + (float)power * 0.2f), length);
    if (second && !getAttribute(second, 0x15))
        setAttribute(second, 0x15, power, roundInt((float)power + (float)power * 0.2f), length);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486388, D_00478BC0), caster->pos, 1.0f);
}

// The particles of the unit.
#include "particle.h"
ParticleDef fireweaponsParticle1(295, 195, 111, 413, 226, 11, 14, -11, 4.0f, 6.0f, 0.0f, 2, 1, 0, 0);
ParticleDef fireweaponsParticle2(130, 116, 76, 87, 194, 120, 74, 0, 32.0f, 5.0f, 0.0f, 1, 1, 2, 0);
ParticleDef fireweaponsParticle3(0, 0, 0, 64, 34, 30, 21, 0, 30.0f, 50.0f, 3.0f, 1, 0, 6, 0);
