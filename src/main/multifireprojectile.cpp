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
