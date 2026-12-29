// HammerOfWrath::HammerOfWrath (unit main/SkillHammerOfWrath), on its own: the HammerOfWrath object is declared only as
// far as its constructor uses it (the frost hammer's item description at 0x58, its rank at 0xA4, how long it lasts at 0xA8).
#include "gameobject.h"
#include "creature.h"
#include "list.h"

void objectAddToRunList(GameObject *o);
extern unsigned char wrathHammerCount;
extern char D_00486488[];       // "fx.lmp"
extern char D_00479330[];       // "spel_he_hammer.anm"
extern char D_00479290[];       // "warhammer+frostburst10,10-20"
extern char D_004792B0[];       // "warhammer+frostburst12,12-24"
extern char D_004792D0[];       // "warhammer+frostburst14,14-26"
extern char D_004792F0[];       // "warhammer+frostburst16,16-28"
extern char D_00479310[];       // "warhammer+frostburst18,18-30"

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

class HammerOfWrath : public GameObject {
public:
    ListHead f4C;               // 0x4C
    ListHead f50;               // 0x50
    item::description weapon;   // 0x58
    int padA0;
    int rank;                   // 0xA4
    int lifetime;               // 0xA8
    char padAC[0xB4 - 0xAC];
    float fB4;
    char padB8[0xC4 - 0xB8];
    Skill *skill;         // 0xC4
    char padC8[0xD8 - 0xC8];
    Point3 start;               // 0xD8
    virtual ~HammerOfWrath();
    HammerOfWrath(Point3 at, short heading, GameObject *caster, int rank, Skill *skill);
};

// A warhammer of frost that falls where it was cast; the rank picks how hard it hits and the skill how long it lasts.
HammerOfWrath::HammerOfWrath(Point3 at, short h, GameObject *caster, int r, Skill *sk) : GameObject(at, 0, 0)
{
    heading = h;
    if (caster)
        listOnewayLink(&f4C, (ListHead *)caster, caster);
    rank = r;
    switch (r) {
    case 0:
        item::create(D_00479290, &weapon, -1, 0);
        break;
    case 1:
        item::create(D_004792B0, &weapon, -1, 0);
        break;
    case 2:
        item::create(D_004792D0, &weapon, -1, 0);
        break;
    case 3:
        item::create(D_004792F0, &weapon, -1, 0);
        break;
    default:
        item::create(D_00479310, &weapon, -1, 0);
        break;
    }
    rank++;
    flags |= 1;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486488, D_00479330), this, 1.0f);
    fB4 = 16384.0f;
    start = pos;
    skill = sk;
    lifetime = sk->getRankValue(1, rank) * 60;
    wrathHammerCount++;
}

// The particles of the unit.
#include "particle.h"
ParticleDef hammerofwrathParticle1(114, 127, 139, 75, 31, 43, 66, 0, 6.1f, 8.0f, 10.3f, 1, 1, 6, 0);
ParticleDef hammerofwrathParticle2(255, 200, 170, 128, 250, 225, 135, 0, 38.0f, 20.0f, 1.4f, 1, 2, 15, 0);
ParticleDef hammerofwrathParticle3(86, 126, 250, 134, 4, 63, 105, 0, 20.0f, 0.0f, 1.4f, 2, 2, 15, 0);
