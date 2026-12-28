// MultiFireProjectile (main/MultiFireProjectile).
#include "gameobject.h"
#include "vec.h"

extern "C" int sprintf(char *, const char *, ...);
void P_DeleteTrail(int id);

extern char D_004783F8[];       // "impct_mtl_ice%d.anm"
extern char D_00478410[];       // "impct_mtl_stone%d.anm"
extern char D_00486290[];       // "fx.lmp"

class MultiFireProjectile : public GameObject {
public:
    ListHead owner;             // 0x4C
    char pad50[0x54 - 0x50];
    float vx, vy, f5C;          // 0x54: velocity
    int done;                   // 0x60
    char pad64[0x68 - 0x64];
    int level;                  // 0x68
    int age;                    // 0x6C: frames in flight
    struct MultiFireSkill *skill;   // 0x70
    int trail;                  // 0x74
    void terminate(int hit);
    void msg_run();
    void msg_collision(GameObject *other);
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

void P_ExtendTrail(int id, Point3 p);
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
extern ParticleDef trailSpark asm("trail_008D7040");

// Flies one step trailing a ribbon; ends on a hit or after 600 frames, otherwise sprays ten sparks.
void MultiFireProjectile::msg_run()
{
    if (done)
        return;
    P_ExtendTrail(trail, pos);
    age++;
    int hit = ((Projectile *)this)->move(*(Point3 *)&vx) & 1;
    if (hit) {
        terminate(hit);
        return;
    }
    if (age >= 0x259) {
        terminate(0);
        return;
    }
    for (int i = 0; i < 10; i++) {
        Point3 vel;
        Point3 at;
        vel = inSphere() * 8.0f;
        at = pos + vel * ((float)(int)eRand() * 0.0000152587890625f);
        P_AddParticle(&trailSpark, &at, &vel, 0.0f);
    }
}

#include "creature.h"
#include "net.h"
#include "player.h"

// The skill, as far as msg_collision reads it: the vptr sits at 0x60.
struct MultiFireSkill {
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
    virtual int getRankValue(int index, int rank);                      // vtable slot 0x58
    virtual void vfn11();
    virtual void vfn12();
    virtual int getDamage(int index, int rank, ListHead *owner);        // vtable slot 0x70
};

#ifdef NONMATCHING
// NONMATCHING: 193 of 196 instructions, same size: in the second rounding retail tests with bc1f and has the `+ 0.5f` arm first, ours tests with
// bc1t and has the arms the other way round, like in spellconvertenemyrun.cpp. The first jump pass does it: the end of the ?: is directly the
// jump over the else part, so it moves the second arm away. With an insn in between that goes away later the order would be retail's.
// (With NONMATCHING defined the headers give 143 of 196: count without the #ifdef.)
inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// To the nearest int. The argument is evaluated twice.
#define ROUND(x) ((int)((x) >= 0.0f ? (x) + 0.5f : (x) - 0.5f))

// One arrow of the fan. A player's arrows share the damage of his bow among them and spare the players and their pets; those of the
// other creatures hurt their enemies for the damage of the rank and up to a fifth more.
void MultiFireProjectile::msg_collision(GameObject *other)
{
    if (!owner.first)
        return;
    int least, most;
    if (((GameObject *)owner.first->object)->flags & 0x40) {
        if (other->flags & 0x1000040)
            return;
        if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x4000000))
            return;
        float scale = skill->getDamage(0, level, &owner) * 0.01f;
        scale /= skill->getRankValue(2, level);
        least = ROUND(player[((Player *)owner.first->object)->slot].damageMin * scale);
        most = ROUND(player[((Player *)owner.first->object)->slot].damageMax * scale);
    } else {
        if (!((Creature *)owner.first->object)->isEnemy(other))
            return;
        least = skill->getDamage(0, level, &owner);
        most = least + ROUND(least * 0.2f * randf(this));
    }
    gameAttackResolver(other, (GameObject *)owner.first->object, least, most, 100000, 0, 0, 0x40000, 0, false);
    terminate(2);
}
#endif
