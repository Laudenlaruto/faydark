// ShockOfFrost::msg_collision (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"

class FrostBoltSkill {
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
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual short getEffectValue(int index, int rank, void *caster);    // vtable slot 0x70
};

class ShockOfFrost : public Projectile {
public:
    char pad54[0x94 - 0x54];
    int rank;                   // 0x94
    char pad98[0xC4 - 0x98];
    int hit;                    // 0xC4
    FrostBoltSkill *skill;      // 0xC8
    GameObject *last;           // 0xCC: what it touched
    void msg_collision(GameObject *other);
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 112/144 aligned, same size 0x24c: retail keeps the rolled value in a fourth saved register (s3) and lays the early-out branches out differently.
// The first enemy of its caster it touches takes a hit worth the skill's value plus up to 20% more.
void ShockOfFrost::msg_collision(GameObject *other)
{
    last = 0;
    if (f4C.first) {
        if (other->flags & 0x20) {
            GameObject *owner = (GameObject *)f4C.first->object;
            if (!((Creature *)owner)->isEnemy(other))
                return;
        } else {
            hit = 1;
        }
    } else if (!(other->flags & 0x20)) {
        hit = 1;
    }
    if (other) {
        if (other->flags & 0x40) {
            if ((int)eRand() < 0)
                return;
        } else if ((other->flags & 0x20) && (*(long long *)((char *)other + 0xA0) & 0x200)) {
            return;
        }
    }
    short v = skill->getEffectValue(0, rank, &f4C);
    item::description d;
    float f = (float)v * 0.1999999881f;
    short hi = v + (int)((float)(int)eRand() * 0.0000152587890625f * f);
    for (int n = 0; n < 4; n++) {
        if (d.attributes[n].type == -1 || d.attributes[n].type == 0x16) {
            d.attributes[n].type = 0x16;
            d.attributes[n].value = 0;
            d.attributes[n].v1 = v;
            d.attributes[n].v2 = hi;
            break;
        }
    }
    gameAttackResolver(other, 0, 0.0f, 0.0f, 100000, 0, 0, 0, &d, false);
    last = other;
    hit = 1;
}
#endif
