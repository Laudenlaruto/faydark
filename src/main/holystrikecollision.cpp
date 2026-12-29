// HolyStrike::msg_collision (unit main/SkillHolyStrike), on its own: the HolyStrike object as holystrikector.cpp has it.
#include "gameobject.h"
#include "creature.h"
#include "list.h"

class HolyStrikeSkill {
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

class HolyStrike : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    ListHead targets;           // 0x58
    short rank;                 // 0x5C
    int stop;                   // 0x60
    int hitFrom;                // 0x64
    HolyStrikeSkill *skill;     // 0x68
    Point3 dir;                 // 0x6C
    int hit;                    // 0x78: it has hurt something
    void msg_collision(GameObject *other);
};

#define ROUND(x) ((x) >= 0.0f ? (int)((x) + 0.5f) : (int)((x) - 0.5f))

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// The first enemy of its owner that it touches is hurt by the skill's value for the rank (more against the undead) and up to 20%
// on top, and glows golden.
void HolyStrike::msg_collision(GameObject *other)
{
    int chance = hit;
    if (chance)
        return;
    if (f54.first && !((Creature *)f54.first->object)->isEnemy(other))
        return;
    if (other->flags & 0x40) {
        if ((int)eRand() < chance)
            return;
    } else if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x200)) {
        return;
    }
    int damage;
    if (*(char *)&((Creature *)other)->species == 0x10)
        damage = skill->getRankValue(1, rank);
    else
        damage = skill->getRankValue(0, rank);
    item::description d;
    float least = damage;
    gameAttackResolver(other, f54.first ? (GameObject *)f54.first->object : 0, least,
                       ROUND(least + least * randf(this) * 0.2f + 0.5f), 100000, 0, 0, 0x80000, &d, false);
    Creature *victim = (Creature *)other;
    victim->glow.r = victim->glow.r2 = 255;
    victim->glow.g = victim->glow.g2 = 200;
    victim->glow.b = victim->glow.b2 = 135;
    victim->glow.a = victim->glow.pad = 64;
    hit = 1;
}
