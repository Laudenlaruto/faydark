// PoisonArrowProjectile (main/SkillPoisonArrow's projectile).
#include "gameobject.h"
#include "creature.h"
#include "net.h"
#include "player.h"

// skill.h clashes with creature.h (both define Spell): a stand-in with the one virtual used.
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
    virtual int getRankValue(int index, int rank);
    virtual void vfn11();
    virtual void vfn12();
    virtual int getDamage(int index, int rank, ListHead *owner);     // vtable slot 0x70
};

extern ParticleDef poisonPoof;
extern char D_00486280[];
extern char D_00478340[];

class PoisonArrowProjectile : public Projectile {
public:
    char pad54[0x60 - 0x54];
    int done;                   // 0x60
    char pad64[0x68 - 0x64];
    int rank;                   // 0x68
    char pad6C[0xAC - 0x6C];
    Skill *skill;               // 0xAC
    void terminate(int hit);
    void msg_run();
    void msg_collision(GameObject *other);
};

// Ends the arrow once: a ring of poison particles, a gas cloud scaled by the skill's rank and a sound.
void PoisonArrowProjectile::terminate(int hit)
{
    if (done)
        return;
    Point3 v;
    *(int *)&v.z = 0;
    for (int i = 0; i <= 0xFFFF; i += 0x135) {
        v.x = icos(i) * 9.0f;
        v.y = isin(i) * 9.0f;
        P_AddParticle(&poisonPoof, &pos, &v, 0.0f);
    }
    if (f4C.first) {
        void *n = blockAlloc(0x70);
        if (n) {
            int a = skill->getRankValue(2, rank) * 12;
            int b = skill->getRankValue(3, rank) * 60;
            new (n) poisonGasSpell(pos, b, a, 0, (GameObject *)f4C.first->object, 5);
        }
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486280, D_00478340), this, 1.0f);
    objectAddToDeleteList(this);
    done = 1;
}

#ifdef NONMATCHING
// NONMATCHING: 147 instructions against 148. All of them match up to the last test, where retail has `beqzl v0` with terminate's
// `move a0,s0` in its delay slot and ours a `beqz` with the `li a1,3` of the call below it.
// Damages the enemy it hits, by the skill's value plus up to a fifth. A player's arrow adds the weapon's damage and, from level 11 and 16
// on, an extra attack flag. A creature that is hit is tinted by the skill's value 3, and the arrow ends.
// A random number from 0 to 1.
static inline float random01(GameObject *o) { return (int)o->eRand() * 0.0000152587890625f; }

void PoisonArrowProjectile::msg_collision(GameObject *other)
{
    if (!f4C.first)
        return;
    int base = skill->getDamage(0, rank, &f4C);
    int most = base + (int)(base * 0.2f * random01(this));
    int attack = 0x10040;
    if (((Creature *)f4C.first->object)->flags & 0x40) {
        if (other->flags & 0x01000040)
            return;
        if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x04000000))
            return;
        if (rank >= 16)
            attack = 0x90040;
        else if (rank >= 11)
            attack = 0x50040;
        gameAttackResolver(other, ((Creature *)f4C.first->object), player[((Player *)f4C.first->object)->slot].damageMin + base, player[((Player *)f4C.first->object)->slot].damageMax + base, 100000, 0, 0, attack, 0, false);
    } else {
        if (!((Creature *)f4C.first->object)->isEnemy(other))
            return;
        gameAttackResolver(other, ((Creature *)f4C.first->object), base, most, 100000, 0, 0, attack, 0, false);
    }
    if (other->flags & 0x20)
        ((Creature *)other)->flash.flashBlue = skill->getRankValue(3, rank);
    terminate(2);
}
#endif
