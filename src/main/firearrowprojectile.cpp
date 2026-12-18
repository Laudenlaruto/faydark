// FireArrowProjectile (main/FireArrowProjectile).
#include "gameobject.h"

extern _texture *haloTexture4;
extern char D_00486260[];       // "fx.lmp"
extern char D_004781C8[];       // "spel_we_firearrow_hit.anm"

class FireArrowProjectile : public GameObject {
public:
    char pad4C[0x54 - 0x4C];
    Point3 vel;                 // 0x54
    int done;                   // 0x60
    char pad64[0x68 - 0x64];
    int age;                    // 0x68: frames in flight
    char pad6C[0x70 - 0x6C];
    Light light;                // 0x70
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

#ifdef NONMATCHING
// NONMATCHING draft of msg_collision (not yet compared, transcribed from the m2c draft with raw offsets): the owner's
// skill gives the damage; a player owner (flag 0x40) hits with a fire attribute, anything else only when it may attack
// the victim (vtable slot 0xA0). A hit leaves a burning patch on the victim (or on the arrow when the victim is solid
// 0x200, or a longer one when it is a player-owned 0x20) and ends the arrow.
struct FireArrowSkillVt {
    char pad00[0x60];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int getValue(int index, int rank, void *at);
};
struct FireArrowOwnerVt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual int canAttack(GameObject *other, GameObject *self);     // vtable slot 0xA0
};

static void addAttr(item::description *d, short type, short v, short v1, short v2)
{
    for (int i = 0; i < 4; i++) {
        if (d->attributes[i].type == -1 || d->attributes[i].type == type) {
            d->attributes[i].type = type;
            d->attributes[i].value = v;
            d->attributes[i].v1 = v1;
            d->attributes[i].v2 = v2;
            return;
        }
    }
}

void FireArrowProjectile::msg_collision(GameObject *other)
{
    item::description d;
    GameObject *owner = *(GameObject **)((char *)this + 0x4C);
    if (!owner)
        return;
    FireArrowSkillVt *sk = *(FireArrowSkillVt **)((char *)this + 0xAC);
    int level = *(int *)((char *)this + 0x6C);
    short base = sk->getValue(0, level, (char *)this + 0x4C);
    int dmg = base + (int)((float)eRand() * 0.000015258789f);
    if (owner->flags & 0x40) {
        if (other->flags & 0x01000040)
            return;
        if ((other->flags & 0x20) && (*(unsigned *)((char *)other + 0xA0) & 0x04000000))
            return;
        addAttr(&d, 0x1F, base, 0x64, base);
        gameAttackResolver(other, owner, 100000.0f, 0.0f, 0, 0, 0, 0, &d, false);
    } else {
        if (!((FireArrowOwnerVt *)owner)->canAttack(other, owner))
            return;
        addAttr(&d, 0x15, 0, 0, 0);
        gameAttackResolver(other, owner, (float)base, (float)dmg, 0, 0, 0, 0, &d, false);
    }
    Point3 at = (other->flags & 0x20) ? pos : other->pos;
    if (!(other->flags & 0x20)) {
        if (other->flags & 0x200)
            new (blockAlloc(sizeof(StaticFire))) StaticFire(pos, 300.0f, 0x3FC, 0.5f);
        else
            new (blockAlloc(sizeof(StaticFire))) StaticFire(other->pos, 300.0f, 0x3FC, 0.5f);
    } else {
        new (blockAlloc(sizeof(StaticFire))) StaticFire(other->pos, level * 60 + 0x78, 0x3FC, 0.5f);
    }
    terminate(2);
}
#endif
