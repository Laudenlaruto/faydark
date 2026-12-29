// FrostShard::msg_collision (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "attribute.h"

class FrostShardSkill {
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

class FrostShard : public Projectile {
public:
    char pad54[0x58 - 0x54];
    short rank;                 // 0x58
    char pad5A[0x70 - 0x5A];
    int hit;                    // 0x70
    FrostShardSkill *skill;     // 0x74
    GameObject *target;         // 0x78
    void msg_collision(GameObject *other);
};

// The first enemy of its caster it touches (other than its own target) takes a hit worth the skill's value for the rank
// plus up to 20% more.
void FrostShard::msg_collision(GameObject *other)
{
    GameObject *owner = 0;
    if (hit == 0 && other != target) {
        if (this->owner.first) {
            if (other->flags & 0x20) {
                owner = (GameObject *)this->owner.first->object;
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
        int v = skill->getEffectValue(2, rank, &this->owner);
        item::description d;
        float range = (float)v * 0.2f;
        setAttribute(&d, 0x16, v, v + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
        gameAttackResolver(other, owner, 0.0f, 0.0f, 100000, 0, 0, 0, &d, false);
        hit = 1;
    }
}
