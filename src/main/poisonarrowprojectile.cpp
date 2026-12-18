// PoisonArrowProjectile (main/SkillPoisonArrow's projectile).
#include "gameobject.h"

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
// NONMATCHING draft of msg_collision (not yet compared, raw offsets): the owner is the linked creature at f4C; a player
// owner (flag 0x40) hits for the skill damage plus its attack rating, anything else only when it may attack the victim
// (vtable slot 0xA0). A player victim (0x20) is poisoned for the skill's value 3, and the arrow ends.
struct PoisonArrowSkillVt {
    char pad00[0x60];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int getValue(int index, int rank, void *at);    // vtable slot 0x70
};
struct PoisonArrowOwnerVt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual int canAttack(GameObject *other, GameObject *self);     // vtable slot 0xA0
};
extern char playerRaw[] asm("player");

void PoisonArrowProjectile::msg_collision(GameObject *other)
{
    if (!f4C.first)
        return;
    GameObject *owner = (GameObject *)f4C.first->object;
    PoisonArrowSkillVt *sk = (PoisonArrowSkillVt *)skill;
    int base = sk->getValue(0, rank, &f4C);
    int dmg = base + (int)((float)eRand() * 0.000015258789f);
    if (owner->flags & 0x40) {
        if (other->flags & 0x01000040)
            return;
        if ((other->flags & 0x20) && (*(unsigned *)((char *)other + 0xA0) & 0x04000000))
            return;
        char *pl = playerRaw + 0xD0 + *(int *)((char *)owner + 0x3C0) * 0x5DB0;
        gameAttackResolver(other, owner, 100000.0f, 0.0f, (float)(*(int *)(pl + 4) + base), (float)(*(int *)(pl + 8) + base), 0, 0, 0, 0);
    } else {
        if (!((PoisonArrowOwnerVt *)owner)->canAttack(other, owner))
            return;
        gameAttackResolver(other, owner, 100000.0f, 0.0f, (float)base, (float)dmg, 0, 0, 0, 0);
    }
    if (other->flags & 0x20)
        *(float *)((char *)other + 0x364) = (float)((PoisonArrowSkillVt *)skill)->getValue(3, rank, skill);
    terminate(2);
}
#endif

#ifdef NONMATCHING
extern ParticleDef poisonFleck;
extern ParticleDef poisonSmoke;
void lightUpdatePosition(Light *l);

// NONMATCHING draft of msg_run (not yet compared; vel/done/rank are at 0x54/0x60/0x68 in the class, the frame counter is
// at 0x6C): flies one step, ends on a hit or after 600 frames, otherwise follows with its light and puffs 46 particles,
// each from a random point in a unit sphere (rejection sampling) around the arrow, alternating smoke and fleck.
void PoisonArrowProjectile::msg_run()
{
    if (done)
        return;
    int *age = (int *)((char *)this + 0x6C);
    (*age)++;
    int hit = move(*(Point3 *)((char *)this + 0x54)) & 1;
    if (hit) {
        terminate(hit);
        return;
    }
    if (*age >= 0x259) {
        terminate(0);
        return;
    }
    Light *lt = (Light *)((char *)this + 0x70);
    *(Point3 *)&lt->x = pos;
    lightUpdatePosition(lt);
    for (int i = 0; i < 0x2E; i++) {
        Point3 d;
        do {
            d.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            d.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            d.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (d.x * d.x + d.y * d.y + d.z * d.z > 1.0f);
        Point3 vel(d.x * 30.0f, d.y * 30.0f, d.z * 30.0f);
        Point3 e;
        do {
            e.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            e.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            e.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (e.x * e.x + e.y * e.y + e.z * e.z > 1.0f);
        Point3 off(e.x * radius * 0.5079949498f, e.y * radius * 0.5079949498f, e.z * radius * 0.5079949498f);
        Point3 at(pos.x + off.x, pos.y + off.y, pos.z + off.z);
        if (i & 1)
            P_AddParticle(&poisonSmoke, &at, &vel, 0.0f);
        else
            P_AddParticle(&poisonFleck, &at, &vel, 0.0f);
    }
}
#endif
