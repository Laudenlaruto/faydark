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
};

extern const float D_00482940;
extern const float D_00482944;
extern const float D_00482948;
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
        Point3 dir(q->x * D_00482944, q->y * D_00482944, q->z * D_00482944);
        fxFlyingFire(&pos, &dir, radius, radius * radius * D_00482940 + D_00482948, true);
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    }
}
