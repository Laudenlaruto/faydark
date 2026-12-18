// ExplodeArrowProjectile::msg_collision (main/ExplodeArrowProjectile), on its own like explodearrowctor.cpp.
#include "gameobject.h"
#include "creature.h"

#ifdef NONMATCHING
struct ExplodeArrowSkillVt {
    char pad00[0x60];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual int getValue(int index, int rank, void *at);    // vtable slot 0x68
};
struct ExplodeArrowOwnerVt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual int canAttack(GameObject *self);    // vtable slot 0xA0
};

class ExplodeArrowProjectile : public Projectile {
public:
    char pad54[0x68 - 0x54];
    int level;                  // 0x68
    char pad6C[0x70 - 0x6C];
    ExplodeArrowSkillVt *skill; // 0x70
    void msg_collision(GameObject *other);
    void terminate(int hit);
};

// NONMATCHING draft (not yet compared, raw owner access): a hit from a player-flagged (0x20) owner that may attack the
// victim damages everything in a box around the arrow, radius from the skill's value 2, then ends the arrow.
void ExplodeArrowProjectile::msg_collision(GameObject *)
{
    if (!f4C.first)
        return;
    GameObject *owner = (GameObject *)f4C.first->object;
    if (!(owner->flags & 0x20))
        return;
    if (!((ExplodeArrowOwnerVt *)owner)->canAttack(owner))
        return;
    float r = (float)skill->getValue(2, level, owner);
    GameObject *found[0x80];
    Point3 hi(pos.x + r, pos.y + r, pos.z + r);
    objectFindInBox(Point3(pos.x - r, pos.y - r, pos.z - r), hi, found, 0x200);
    for (GameObject **p = found; *p; p++) {
        GameObject *v = *p;
        if (((ExplodeArrowOwnerVt *)owner)->canAttack(v)) {
            float dmg = (float)skill->getValue(0, level, owner);
            gameAttackResolver(v, owner, 100000.0f, 0.0f, (int)dmg, (int)(dmg * 0.1999999881f * ((float)(int)eRand() * 0.0000152587890625f)), 0, 0, 0, false);
        }
    }
    terminate(2);
}
#endif
