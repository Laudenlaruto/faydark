// HolyBolt::msg_run (unit main/SkillDismissUndead).
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "light.h"
#include "particle.h"
#include "vec.h"

float icos(int a);
float isin(int a);
void soundPan2D(int id, Point3 *at, float pan);
extern char D_00486500[];       // "fx.lmp"
extern char D_004797A0[];       // the bounce sound
extern ParticleDef skullHitParticle;

#ifdef NONMATCHING
// NONMATCHING: first draft, 205/392 aligned, size 0x628 vs 0x620: retail keeps one float register fewer (frame 320 vs 352) and orders the heading clamp differently.
// The bolt turns toward its target at most 0x444 a frame, flies at 240 a second with a corkscrew wobble, bounces off walls
// with a spray of sparks, and expires when its time is up.
void HolyBolt::msg_run()
{
    if (f64) {
        GameObject *t = (GameObject *)f64;
        f68.x = t->pos.x;
        f68.y = t->pos.y;
        f68.z = t->pos.z + 36.0f;
        short d = iatan2(f68.y - pos.y, f68.x - pos.x) - heading;
        short n = d;
        if (n < 0)
            n = -n;
        short nh = d + heading;
        if (n >= 0x444) {
            if (d <= 0)
                nh = heading - 0x444;
            else
                nh = heading + 0x444;
        }
        heading = nh;
        if (((GameObject *)f64)->flags & 8)
            f64 = 0;
    }
    f58.x = icos(heading) * 240.0f;
    f58.y = isin(heading) * 240.0f;
    short y = (short)(f68.z - pos.z);
    if ((unsigned short)(y + 9) < 0x13)
        f58.z = 0.0f;
    else if (y > 0)
        f58.z = 50.0f;
    else
        f58.z = -50.0f;
    Point3 *p = &pos;
    int hit = move(f58);
    Point3 side(f58.y, -f58.x, 0.0f);
    side = side * (1.0f / sqrtf(side.x * side.x + side.y * side.y + side.z * side.z));
    Point3 up(0.0f, 0.0f, 1.0f);
    Point3 w = side * (icos(frameNm * 0x1AE0) * 0.7539999485f) + up * (isin(frameNm * 0x1AE0) * 0.7539999485f);
    w += *p;
    Point3 d2(icos(heading) * 10.0f, isin(heading) * 10.0f, 0.0f);
    P_ExtendTrail(fB4, w + d2);
    if (hit == 1) {
        heading = heading + (int)(eRand() % 32767) - 0x4000;
        int i = 9;
        do {
            short a = heading + (int)(eRand() % 32767) - 0x4000;
            Point3 to(pos.x + icos(a) * 24.0f, pos.y + isin(a) * 24.0f, pos.z);
            Point3 delta = to - pos;
            if (!(worldHitscan(world, pos, delta, 0.0f, 0x40000000) > 0.0f))
                heading = a;
            i--;
        } while (i >= 0);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486500, D_004797A0), this, 1.0f);
        int n2 = 0;
        do {
            Point3 v;
            do {
                v.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
                v.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
                v.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            n2++;
            v.x *= 57.59999847f;
            v.y *= 57.59999847f;
            v.z *= 57.59999847f;
            P_AddParticle(&skullHitParticle, &pos, &v, 0.0f);
        } while (n2 < 25);
    }
    soundPan2D(fB0, &pos, 1.0f);
    light.x = pos.x;
    light.y = pos.y;
    light.z = pos.z;
    lightUpdatePosition(&light);
    if (frameNm >= f54 && this)
        delete this;
}
#endif
