// ExplodeArrowProjectile::msg_collision (main/ExplodeArrowProjectile), on its own like explodearrowctor.cpp.
#include "gameobject.h"
#include "vec.h"
#include "creature.h"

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

static inline float random01(GameObject *o) { return (int)o->eRand() * 0.0000152587890625f; }

void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
extern ParticleDef trail_008D7090;

// Flies one step along its velocity, ends on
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
        vel = inSphere() * 3.0f;
        at = pos + *(Point3 *)&vx * 0.016666666f * ((float)(int)eRand() * 0.0000152587890625f);
        P_AddParticle(&trail_008D7090, &at, &vel, 0.0f);
    }
}

// A hit on an enemy of the archer damages every enemy in a box around the arrow (its size is the skill's value 2), then ends the arrow; from level 6 and 12 on the blast carries an extra attack flag.
void ExplodeArrowProjectile::msg_collision(GameObject *other)
{
    if (!f4C.first || !(((Creature *)f4C.first->object)->flags & 0x20) || !((Creature *)f4C.first->object)->isEnemy(other))
        return;
    int attack = 0;
    int range = skill->getValue(2, level, ((Creature *)f4C.first->object));
    if (level >= 6)
        attack = level < 12 ? 0x40000 : 0x80000;
    float r = range;
    Point3 lo(pos.x - r, pos.y - r, pos.z - r);
    Point3 hi(pos.x + r, pos.y + r, pos.z + r);
    GameObject *found[512];
    objectFindInBox(lo, hi, found, 512);
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (((Creature *)f4C.first->object)->isEnemy(o)) {
            float damage = skill->getValue(0, level, ((Creature *)f4C.first->object));
            int most = (int)(damage + damage * 0.2f * random01(this));
            gameAttackResolver(o, ((Creature *)f4C.first->object), damage, most, 100000, 0, 0, attack, 0, false);
        }
    }
    terminate(2);
}

extern "C" int sprintf(char *, const char *, ...);
void makeExplosion(Point3 at, float size);
void gameSetCameraShake(float amount, bool quiet);
extern char D_004784B8[];       // "impct_mtl_ice%d.anm"
extern char D_004784D0[];       // "impct_mtl_stone%d.anm"
extern char D_004784E8[];
extern char D_004862A0[];       // "fx.lmp"

// The larger of two, by the EE's own instruction like minF in spellharmtouchrun.cpp: retail has max.s f12,f20,f12 with the constant first, and
// every maximum in C++ (>?, ?:, if) puts it second and schedules the product differently.
static inline float maxF(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

// Complete and identical to retail with maxF. Ends the arrow once; a hit sounds off on ice or stone, blows up with a flash and shakes the
// camera.
void ExplodeArrowProjectile::terminate(int hit)
{
    if (!done) {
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
            makeExplosion(pos, maxF(1.0f, level * 0.1f));
            new (blockAlloc(0xBC)) LightEffect(pos, 255.0f, 10.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120.0f, 60.0f, 0.5f, 0.25f);
            gameSetCameraShake((float)(level / 2), false);
        }
        objectAddToDeleteList(this);
        done = 1;
    }
}
// The particles of the unit.
#include "particle.h"
extern ParticleDef trail asm("trail_008D7090");
ParticleDef trail(193, 112, 39, 61, 54, 51, 33, 14, 16.0f, 0.3f, -0.4f, 1, 2, 2, 0);
