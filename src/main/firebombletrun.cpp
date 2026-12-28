// FireBomblet::msg_run (main/FireBomblet), on its own.
#define FIREBOMBLET_CPP         // declarations in gameobject.h
#define FIREBOMBLET_RUN
#include "gameobject.h"
#include "light.h"
#include "item.h"
#include "attribute.h"
#include "insphere.h"
#include "particle.h"
#include "vec.h"

void *blockAlloc(int size);
int gamePositionVisible(Point3 *p, float range);
void soundChangeSequenceVolume(int id, float volume);
void soundStopSound(int id);
void objectUpdateInGrid(GameObject *o);
void objectAddToDeleteList(GameObject *o);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
void fxFlyingFire(Point3 *at, Point3 *dir, float a, float b, bool c);
extern char cutMode;
extern ParticleDef sparkParticle asm("sparkParticle_008D62D0");     // static in the unit

inline float length3(const Point3 &a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// Falls and burns like the small ones (FireBombletJr::msg_run). Where it bounces sparks fly, and the first time it may break into small
// ones; the light flares up then and fades.
void FireBomblet::msg_run()
{
    Point3 v, at;
    int hit = 0;
    int done = 0;
    int dead = 0;
    if (!f9C) {
        if (f94 == -1)
            gamePositionVisible(&pos, 960.0f);
        pos += f4C;
        fA8 += fAA;
        f4C.z += -0.10973197f;
        if (f4C.z < -7.033964f) {
            f4C.z = -7.033964f;
            done = f9A != 0;
        }
        if (f94 != -1) {
            float volume = length3(f4C) * 0.14216735f;
            if (volume > 1.0f)
                volume = 1.0f;
            soundChangeSequenceVolume(f94, volume);
        }
        objectUpdateInGrid(this);
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
        if (!f98 && f4C.z < 0.0f)
            f98 = 1;
        if (f98 && !done) {
            float floor = worldFindHeight(world, pos, 4.0f) + radius;
            if (pos.z <= floor) {
                if (length3(f4C) < 1.0f) {
                    dead = 1;
                } else {
                    if (floor - pos.z > 18.0f) {
                        f4C.x = -f4C.x;
                        f4C.y = -f4C.y;
                    }
                    pos.z = floor;
                    fA0 = floor - radius;
                    hit = 1;
                    bounce();
                }
            }
            if (!(frameNm & 7)) {
                Point3 lo(pos.x - radius, pos.y - radius, pos.z - radius);
                Point3 hi(pos.x + radius, pos.y + radius, pos.z + radius);
                GameObject *list[64];
                objectFindInBox(lo, hi, list, 0x40);
                item::description d;
                setAttribute(&d, 21, 1, 1, 0);
                for (int i = 0; list[i]; i++) {
                    GameObject *o = list[i];
                    if (o != this)
                        gameAttackResolver(o, this, 2.0f, 2.0f, 100000, 0, 0, 0x100C040, &d, false);
                }
            }
        }
    }
    if (f98 && pos.z < fA4)
        dead = 1;
    if (dead) {
        objectAddToDeleteList(this);
        if (f94 >= 0)
            soundStopSound(f94);
        return;
    }
    fxFlyingFire(&pos, &f4C, (unsigned char)c28, 1.0f, false);
    if (hit) {
        int count = 309;
        float speed = 14.0f;
        if (f9A > 1) {
            count = 77;
            speed = 3.5f;
        }
        if (cutMode)
            *(int *)((char *)this + 0x44) = 0x246553;
        for (int i = 0; i < count; i++) {
            v = randomPoint(this) * speed;
            if (v.z < 0.0f)
                v.z = -v.z;
            at = pos + randomPoint(this) * 14.0f;
            P_AddParticle(&sparkParticle, &at, &v, 0.0f);
        }
        if (f9A == 1) {
            if ((syncRand() & 3) || cutMode) {
                int n = (unsigned)syncRand() % 3 + 2;
                if (cutMode)
                    n = 5;
                for (int k = 0; k < n; k++)
                    new (blockAlloc(sizeof(FireBombletJr))) FireBombletJr(this);
                fB0 = 1 << (syncRand() & 3);
            }
            fAA = 0xA37;
        } else {
            fAA = (short)fAA / 2;
        }
    }
    if (!f9C) {
        if (!f99) {
            if (hit) {
                lightSetRadius(&light, 240.0f);
                f99 = 1;
            }
        } else if (light.radius > 24.0f) {
            lightSetRadius(&light, light.radius - 12.0f);
        }
    }
}
