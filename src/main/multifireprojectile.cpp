// MultiFireProjectile (main/MultiFireProjectile).
#include "gameobject.h"

extern "C" int sprintf(char *, const char *, ...);
void P_DeleteTrail(int id);

extern char D_004783F8[];       // "impct_mtl_ice%d.anm"
extern char D_00478410[];       // "impct_mtl_stone%d.anm"
extern char D_00486290[];       // "fx.lmp"

class MultiFireProjectile : public GameObject {
public:
    char pad4C[0x60 - 0x4C];
    int done;                   // 0x60
    char pad64[0x74 - 0x64];
    int trail;                  // 0x74
    void terminate(int hit);
    void msg_run();
    void msg_collision(GameObject *other);
};

// Ends the projectile once; a hit sounds off on ice (in the ice levels) or stone.
void MultiFireProjectile::terminate(int hit)
{
    if (!done) {
        P_DeleteTrail(trail);
        if (hit) {
            char name[0x40];
            if (levelFlags & 0x40000) {
                sprintf(name, D_004783F8, (eRand() & 3) + 1);
                addEffect(8, pos);
            } else {
                sprintf(name, D_00478410, (eRand() & 3) + 1);
                addEffect(2, pos);
            }
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486290, name), this, 1.0f);
        }
        objectAddToDeleteList(this);
        done = 1;
    }
}

#ifdef NONMATCHING
void P_ExtendTrail(int id, Point3 p);
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
extern ParticleDef trailSpark asm("trail_008D7040");

// NONMATCHING draft of msg_run (not yet compared; vel/frame counter/trail via raw offsets): extends the ribbon to the
// current position, flies one step, ends on a hit or after 600 frames, otherwise sprays 10 sparks from a random point
// inside the unit sphere scaled by 8 and a random fraction.
void MultiFireProjectile::msg_run()
{
    if (done)
        return;
    P_ExtendTrail(trail, pos);
    int *age = (int *)((char *)this + 0x6C);
    (*age)++;
    int hit = ((Projectile *)this)->move(*(Point3 *)((char *)this + 0x54)) & 1;
    if (hit) {
        terminate(hit);
        return;
    }
    if (*age >= 0x259) {
        terminate(0);
        return;
    }
    for (int i = 0; i < 10; i++) {
        Point3 d;
        do {
            d.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            d.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            d.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (d.x * d.x + d.y * d.y + d.z * d.z > 1.0f);
        Point3 vel(d.x * 8.0f, d.y * 8.0f, d.z * 8.0f);
        float f = (float)(int)eRand() * 0.0000152587890625f;
        Point3 off(vel.x * f, vel.y * f, vel.z * f);
        Point3 at(pos.x + off.x, pos.y + off.y, pos.z + off.z);
        P_AddParticle(&trailSpark, &at, &vel, 0.0f);
    }
}
#endif

#ifdef NONMATCHING
struct MultiFireSkillVt {
    char pad00[0x60];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int getRankValue(int index, int rank, void *at);    // vtable slot 0x58
    virtual void v11(); virtual void v12();
    virtual int getValue(int index, int rank, void *at);        // vtable slot 0x70
};
struct MultiFireOwnerVt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual int canAttack(GameObject *self);    // vtable slot 0xA0
};
extern char playerRaw[] asm("player");

// NONMATCHING draft of msg_collision (not yet compared, raw offsets; the damage rounding is simplified): a player owner
// (flag 0x40) hits with the skill's value scaled by its attack rating, anything else with the value and a random
// spread, only when it may attack the victim (vtable slot 0xA0); either way the projectile ends.
void MultiFireProjectile::msg_collision(GameObject *other)
{
    if (!*(int *)((char *)this + 0x4C))
        return;
    GameObject *owner = (GameObject *)((ListNode *)*(int *)((char *)this + 0x4C))->object;
    MultiFireSkillVt *sk = *(MultiFireSkillVt **)((char *)this + 0x70);
    int rank = *(int *)((char *)this + 0x68);
    float lo;
    float hi;
    if (owner->flags & 0x40) {
        if (other->flags & 0x01000040)
            return;
        if ((other->flags & 0x20) && (*(unsigned *)((char *)other + 0xA0) & 0x04000000))
            return;
        char *pl = playerRaw + *(int *)((char *)owner + 0x3C0) * 0x5DB0;
        float scale = (float)sk->getValue(0, rank, (char *)this + 0x4C) * 0.009999999776f / (float)sk->getRankValue(2, rank, sk);
        lo = (float)*(int *)(pl + 0xD4) * scale;
        hi = (float)*(int *)(pl + 0xD8) * scale;
    } else {
        if (!((MultiFireOwnerVt *)owner)->canAttack(owner))
            return;
        int v = sk->getValue(0, rank, (char *)this + 0x4C);
        lo = (float)v;
        hi = lo * 0.1999999881f * ((float)(int)eRand() * 0.0000152587890625f) + lo;
    }
    gameAttackResolver(other, owner, 100000.0f, 0.0f, (int)lo, (int)hi, 0, 0, 0, false);
    terminate(2);
}
#endif
