// ExplodeArrowProjectile::msg_collision (main/ExplodeArrowProjectile), on its own like explodearrowctor.cpp.
#include "gameobject.h"
#include "vec.h"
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
    float vx, vy, f5C;          // 0x54: velocity
    int done;                   // 0x60
    int f64;
    int level;                  // 0x68
    int age;                    // 0x6C: frames in flight
    ExplodeArrowSkillVt *skill; // 0x70
    void msg_collision(GameObject *other);
    void msg_run();
    void terminate(int hit);
    // A random point in the unit ball.
    Point3 inSphere()
    {
        Point3 v;
        do {
            v.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        return v;
    }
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

#ifdef NONMATCHING
extern "C" int sprintf(char *, const char *, ...);
void makeExplosion(Point3 at, float size);
void gameSetCameraShake(float amount, bool quiet);
extern char D_004784B8[];       // "impct_mtl_ice%d.anm"
extern char D_004784D0[];       // "impct_mtl_stone%d.anm"
extern char D_004784E8[];
extern char D_004862A0[];       // "fx.lmp"

// NONMATCHING draft (aligned 108/143; the explosion size comes from a max.s the draft could not show, guessed 2.0):
// ends the arrow once; a hit sounds off on ice or stone, blows up with a flash and shakes the camera.
void ExplodeArrowProjectile::terminate(int hit)
{
    if (!*(int *)((char *)this + 0x60)) {
        if (hit) {
            char name[0x40];
            if (levelFlags & 0x40000) {
                sprintf(name, D_004784B8, (eRand() & 3) + 1);
                addEffect(8, pos);
            } else {
                sprintf(name, D_004784D0, (eRand() & 3) + 1);
                addEffect(2, pos);
            }
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004862A0, name), this, 1.0f);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004862A0, D_004784E8), this, 1.0f);
            makeExplosion(pos, 2.0f);
            void *fx = blockAlloc(0xBC);
            if (fx)
                new (fx) LightEffect(pos, 0, 0, 255.0f, 10.0f, 10.0f, 0, 0, 0, 0, 0, 120.0f, 60.0f);
            gameSetCameraShake((float)(level / 2), false);
        }
        objectAddToDeleteList(this);
        *(int *)((char *)this + 0x60) = 1;
    }
}
#endif

#ifdef NONMATCHING
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
extern ParticleDef trailSpark asm("trail_008D7090");

// NONMATCHING draft (aligned 57/183): flies one step along its velocity, ends on
// a hit or after 600 frames, otherwise sprays 6 sparks from a random point inside the unit sphere scaled by 3, offset
// by a random fraction of the arrow's velocity.
void ExplodeArrowProjectile::msg_run()
{
    if (done)
        return;
    age++;
    Point3 *v = (Point3 *)&vx;
    int hit = move(*v) & 1;
    if (hit) {
        terminate(1);
        return;
    }
    if (age >= 0x259) {
        terminate(0);
        return;
    }
    for (int i = 0; i < 6; i++) {
        Point3 vel;
        Point3 at;
        Point3 step;
        vel = inSphere() * 3.0f;
        step = *v * 0.016666666f;
        at = pos + step * ((float)(int)eRand() * 0.0000152587890625f);
        P_AddParticle(&trailSpark, &at, &vel, 0.0f);
    }
}
#endif
