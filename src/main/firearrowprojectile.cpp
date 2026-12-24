// FireArrowProjectile (main/FireArrowProjectile).
#include "gameobject.h"
#include "creature.h"
#include "net.h"
#include "player.h"
#include "attribute.h"

extern _texture *haloTexture4;
extern char D_00486260[];       // "fx.lmp"
extern char D_004781C8[];       // "spel_we_firearrow_hit.anm"

// The fire arrow skill as far as the arrow reads it.
class FireArrowSkill {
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
    virtual int getDamage(int index, int rank, ListHead *owner);     // vtable slot 0x70
};

class FireArrowProjectile : public GameObject {
public:
    ListHead f4C;               // 0x4C: linked to the archer
    char pad50[0x54 - 0x50];
    Point3 vel;                 // 0x54
    int done;                   // 0x60
    char pad64[0x68 - 0x64];
    int age;                    // 0x68: frames in flight
    int level;                  // 0x6C
    Light light;                // 0x70
    FireArrowSkill *skill;      // 0xAC
    void msg_draw();
    void msg_run();
    void terminate(int hit);
    void msg_collision(GameObject *other);
};

void fxFlyingFire(Point3 *at, Point3 *dir, float a, float b, bool c);

// A red halo; the arrow's radius sets the spin.
void FireArrowProjectile::msg_draw()
{
    P_FaceSprite(pos, 10.0f, radius * 1408.0f, 0x93, 0x62, 0x49, 0x49, haloTexture4, 0, 6);
}

// Ends the arrow once; a hit (1) leaves a burning patch and any hit plays the sound.
void FireArrowProjectile::terminate(int hit)
{
    if (!done) {
        if (hit == 1)
            new (blockAlloc(sizeof(StaticFire))) StaticFire(pos, 300.0f, 0x3FC, 0.5f);
        if (hit)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486260, D_004781C8), this, 1.0f);
        objectAddToDeleteList(this);
        done = 1;
    }
}

// Flies one step along its velocity; it ends on a hit or after 600 frames, otherwise it trails fire and its light follows.
void FireArrowProjectile::msg_run()
{
    Point3 *q = &vel;
    if (!done) {
        age++;
        int hit = ((Projectile *)this)->move(*q) & 1;
        if (hit) {
            terminate(hit);
            return;
        }
        if (age >= 0x259) {
            terminate(0);
            return;
        }
        Point3 dir(q->x * 0.016666666f, q->y * 0.016666666f, q->z * 0.016666666f);
        fxFlyingFire(&pos, &dir, radius, radius * radius * 0.021989f + 0.267f, true);
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    }
}

// A random number from 0 to 1.
static inline float random01(GameObject *o) { return (int)o->eRand() * 0.0000152587890625f; }

// Damages the enemy it hits by the skill's value plus up to a fifth, as fire, and leaves a patch burning where it was. A player's arrow
// hits with the weapon's damage and carries the skill's value as a fire attribute and, from level 6, 11 and 16 on, an extra attack flag.
void FireArrowProjectile::msg_collision(GameObject *other)
{
    item::description weapon;
    if (!f4C.first)
        return;
    int base = skill->getDamage(0, level, &f4C);
    int most = base + (int)(base * 0.2f * random01(this));
    int attack = 0x60;
    if (((Creature *)f4C.first->object)->flags & 0x40) {
        if (other->flags & 0x01000040)
            return;
        if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x04000000))
            return;
        if (level >= 16)
            attack = 0x200060;
        else if (level >= 11)
            attack = 0x80060;
        else if (level >= 6)
            attack = 0x40060;
        setAttribute(&weapon, 31, 100, base, base);
        gameAttackResolver(other, ((Creature *)f4C.first->object), player[((Player *)f4C.first->object)->slot].damageMin, player[((Player *)f4C.first->object)->slot].damageMax, 100000, 0, 0, attack, &weapon, false);
    } else {
        if (!((Creature *)f4C.first->object)->isEnemy(other))
            return;
        setAttribute(&weapon, 21, 0, 0, 0);
        gameAttackResolver(other, ((Creature *)f4C.first->object), base, most, 100000, 0, 0, attack, &weapon, false);
    }
    if (other->flags & 0x20)
        new (blockAlloc(sizeof(StaticFire))) StaticFire(other->pos, 300.0f, level * 60 + 120, 0.5f);
    else if (other->flags & 0x200)
        new (blockAlloc(sizeof(StaticFire))) StaticFire(pos, 300.0f, 1020, 0.5f);
    else
        new (blockAlloc(sizeof(StaticFire))) StaticFire(other->pos, 300.0f, 1020, 0.5f);
    terminate(2);
}
