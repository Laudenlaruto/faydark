// ShockOfFrost::msg_collision (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "attribute.h"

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
    short rank;                 // 0x94
    char pad96[0xC4 - 0x96];
    int hit;                    // 0xC4
    FrostBoltSkill *skill;      // 0xC8
    GameObject *last;           // 0xCC: what it touched
    void msg_collision(GameObject *other);
};

// The first enemy of its caster it touches takes a hit worth the skill's value plus up to 20% more.
void ShockOfFrost::msg_collision(GameObject *other)
{
    last = 0;
    if (this->owner.first) {
        if (other->flags & 0x20) {
            GameObject *owner = (GameObject *)this->owner.first->object;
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
        } else if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x200)) {
            return;
        }
    }
    short v = skill->getEffectValue(0, rank, &this->owner);
    item::description d;
    float range = (float)v * 0.2f;
    setAttribute(&d, 0x16, v, v + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
    gameAttackResolver(other, 0, 0.0f, 0.0f, 100000, 0, 0, 0, &d, false);
    last = other;
    hit = 1;
}
