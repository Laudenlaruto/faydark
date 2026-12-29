// ColdArrowProjectile::msg_collision (main/ColdArrowProjectile), on its own like explodearrowcollision.cpp.
#include "gameobject.h"
#include "attribute.h"
#include "creature.h"
#include "light.h"
#include "net.h"
#include "player.h"

// The cold arrow skill as far as the arrow reads it.
class ColdArrowSkill {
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
    virtual int getRankValue(int index, int rank);                  // vtable slot 0x58
    virtual void vfn11();
    virtual void vfn12();
    virtual int getDamage(int index, int rank, ListHead *owner);     // vtable slot 0x70
};

class ColdArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    float f5C;
    int done;                   // 0x60
    short heading;              // 0x64
    int level;                  // 0x68
    int age;                    // 0x6C: frames in flight
    Light light;                // 0x70
    ColdArrowSkill *skill;      // 0xAC
    void terminate(int hit);
    void msg_collision(GameObject *other);
};

// A random number from 0 to 1.
static inline float random01(GameObject *o) { return (int)o->eRand() * 0.0000152587890625f; }

// Damages the enemy it hits by the skill's value plus up to a fifth, with a burst of ice. A player's arrow hits with the weapon's damage, carries the skill's value 2 as a cold attribute and, from level 11 and 16 on, an extra attack flag. A creature that is hit is tinted by half of value 3.
void ColdArrowProjectile::msg_collision(GameObject *other)
{
    if (!owner.first)
        return;
    int attack = 0x40;
    item::description weapon;
    if (owner.first && (((Creature *)owner.first->object)->flags & 0x40)) {
        if (other->flags & 0x01000040)
            return;
        if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x04000000))
            return;
        addEffect(10, pos);
        if (level >= 16)
            attack |= 0x80000;
        else if (level >= 11)
            attack |= 0x40000;
        setAttribute(&weapon, 32, 100, skill->getDamage(2, level, &owner), skill->getDamage(2, level, &owner));
        gameAttackResolver(other, ((Creature *)owner.first->object), player[((Player *)owner.first->object)->slot].damageMin, player[((Player *)owner.first->object)->slot].damageMax, 100000, 0, 0, attack, &weapon, false);
    } else {
        if (!((Creature *)owner.first->object)->isEnemy(other))
            return;
        addEffect(10, pos);
        int base = skill->getDamage(0, level, &owner);
        int most = base + (int)(base * 0.2f * random01(this));
        gameAttackResolver(other, ((Creature *)owner.first->object), base, most, 100000, 0, 0, attack, 0, false);
    }
    if (other->flags & 0x20)
        ((Creature *)other)->flash.flashRed += skill->getRankValue(3, level) / 2;
    terminate(2);
}
