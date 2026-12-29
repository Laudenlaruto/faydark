// Unit main/FireBomblet.
#define FIREBOMBLET_CPP      // gameobject.h declares three functions only here: for every file, they change Rondo::msg_run (tools/fragile.py)
#include "gameobject.h"
#include "light.h"
#include "item.h"
#include "math3d.h"
#include "vec.h"
#include "attribute.h"
inline float length3(const Point3 &a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
inline float lengthSq(const Point3 &a) { return a.x * a.x + a.y * a.y + a.z * a.z; }

extern GameObject::resourceMap bombResMap[];
extern const char D_00477758[]; // "frequency"
extern const char D_004860B8[]; // "skydrop"
extern const char D_004860C0[]; // "fireOK"
void objectAddToRunList(GameObject *o);

// A fire bomb dropper: "frequency" seconds (60 frames each, default 240 frames) between drops, from a random start.
FireBomb::FireBomb(Point3 pos, short heading, char **tags) : GameObject(pos, bombResMap, tags)
{
    radius = 60.0f;
    this->heading = heading;
    flags = 0x4001;
    f4D = 0;
    objectAddToRunList(this);
    if (findTagString((char *)D_00477758, 0))
        f50 = findTagInt((char *)D_00477758, 0) * 60;
    else
        f50 = 240;
    if (findTagString((char *)D_004860B8, 0))
        f4E = findTagInt((char *)D_004860B8, 0);
    else
        f4E = 0;
    if (findTagString((char *)D_004860C0, 0))
        f4F = findTagInt((char *)D_004860C0, 0);
    else
        f4F = 1;
    f54 = syncRand() % f50;
}

int gamePositionVisible(Point3 *p, float range);
void *blockAlloc(int size);
extern const char D_004860C8[]; // "script"

// Every f50 frames, if its position is visible, throws a FireBomblet from a random angle; with "skydrop" set it comes from
// 401 away with a velocity towards the dropper, otherwise from a random distance 332..717 and 1037 below with none.
void FireBomb::msg_run()
{
    if (f54++ == f50) {
        f54 = 0;
        if (!findTagString((char *)D_004860C8, 0) || scriptStart(findTagString((char *)D_004860C8, 0))) {
            if (gamePositionVisible(&pos, 960.0f)) {
                short a = heading + (int)((unsigned)syncRand() % 8123) - 4061;
                Point3 dir;
                dir.x = icos(a);
                dir.y = isin(a);
                dir.z = 0.0f;
                dir *= 1.0f / sqrtf(dot(dir, dir));
                Point3 at;
                if (f4E) {
                    Point3 vel;
                    at = pos + Point3(dir.x * 401.0f, dir.y * 401.0f, dir.z);
                    vel.z = -7.0339639f;
                    at.z += 357.0f;
                    vel.x = (pos.x - at.x) * 1.17998497f * 0.016666667f;
                    vel.y = (pos.y - at.y) * 1.17998497f * 0.016666667f;
                    void *p = blockAlloc(sizeof(FireBomblet));
                    if (p)
                        new (p) FireBomblet(pos, this->heading, (char *)&f4D, at, &vel, f4F);
                } else {
                    int d = (unsigned)syncRand() % 386 + 332;
                    at = pos + Point3(dir.x * d, dir.y * d, dir.z);
                    at.z += -1037.0f;
                    void *p = blockAlloc(sizeof(FireBomblet));
                    if (p)
                        new (p) FireBomblet(pos, this->heading, (char *)&f4D, at, 0, f4F);
                }
            }
        }
    }
}

FireBomblet::~FireBomblet() { lightDeactivate(&light); }

#include "lightset.h"

// Thrown from `pos` towards `target` (or with a given velocity), glowing orange; `owner` is the thrower.
FireBomblet::FireBomblet(Point3 target, short heading, char *owner, Point3 pos, Point3 *vel, int n)
    : GameObject(pos, bombResMap, 0),
      light(pos, 0xFF, 0x80, 0, -0x10, 120.0f, 0.0f)
{
    c28 = 12;
    radius = 12.0f;
    fAC = (int)owner;
    flags = 0x4001;
    if (!vel) {
        f9B = 0;
        f4C.z = 16.0f;
        fA4 = pos.z;
        f4C.x = (target.x - this->pos.x) * 0.267003f * 0.016666666f;
        f4C.y = (target.y - this->pos.y) * 0.267003f * 0.016666666f;
    } else {
        f9B = 1;
        f4C = *vel;
        fA4 = target.z - (this->pos.z - target.z) * 3.0f;
    }
    this->heading = heading - 0x4000;
    fAA = 0x269;
    f94 = -1;
    fB0 = -1;
    f9D = n;
    f98 = 0;
    f99 = 0;
    fA0 = 0;
    f9A = 0;
    fA8 = 0;
    f9C = 0;
    objectAddToRunList(this);
}

struct Amb4 {
    short s[4];
};
extern Amb4 D_004860D0[];
void matIdent(Matrix34 *m);
void matTrans(Matrix34 *m, float x, float y, float z);
void matRot(Matrix34 *m, int axis, short angle);
void matRot(Matrix33 *m, int axis, short angle);

// Same as FireBomblet::msg_draw, with the tumble angle at 0x5A and the draw flags in the 64-bit field at 0x68.
extern Amb4 D_004860D8[];
void FireBombletJr::msg_draw()
{
    Matrix34 mat;
    Amb4 amb = D_004860D8[0];
    lightSetAmbientOffset(amb.s);
    lightSetAmbientOnly();
    matIdent(&mat);
    matTrans(&mat, pos.x, pos.y, pos.z);
    matRot(&mat, 2, heading);
    matRot(&mat, 0, f5A);
    modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, 0, f68, 0, 0);
    lightResetOptionalParams();
}

static inline Point3 randomInSphere()
{
    Point3 v;
    float len;
    do {
        v.x = syncRand() * 0.0000152587890625f * 2.0f - 1.0f;
        v.y = syncRand() * 0.0000152587890625f * 2.0f - 1.0f;
        v.z = syncRand() * 0.0000152587890625f * 2.0f - 1.0f;
        len = v.x * v.x + v.y * v.y + v.z * v.z;
    } while (len > 1.0f);
    return v;
}

// Spawned by a FireBomblet at a random point within 5 of it, flung in a random direction at half the parent's level speed and a bit more, away
// from the way the parent was going, and rising with a random half to all of the parent's speed.
FireBombletJr::FireBombletJr(FireBomblet *parent) : GameObject(parent->pos + randomInSphere() * 5.0f, bombResMap, 0)
{
    Point3 dir(parent->f4C.x, parent->f4C.y, 0.0f);
    c28 = 6;
    Point3 up(0.0f, -1.0f, 0.0f);
    radius = 6.0f;
    flags = 0x4001;
    float len = length3(dir);
    heading = parent->heading + (int)((unsigned)syncRand() % 32000) - 0x4000;
    Matrix33 m;
    matIdent(&m);
    matRot(&m, 2, heading);
    matTransform(&f4C, &m, &up);
    float s = len * 0.5f + syncRand() * 0.0000152587890625f * 0.5f;
    f4C *= s;
    if (dot(f4C, parent->f4C) < 0.707f) {
        f4C.x = -f4C.x;
        f4C.y = -f4C.y;
    }
    f4C.z = parent->f4C.z * (syncRand() * 0.0000152587890625f * 0.5f + 0.5f);
    f58 = 0;
    f5A = 0;
    f5C = (int)((syncRand() * 0.0000152587890625f + 0.5f) * 2615.0f);
    f60 = parent->fA4;
    f59 = parent->f9D;
    f68 = 1 << (syncRand() & 3);
    objectAddToRunList(this);
}

extern char cutMode;
void *blockAlloc(int size);

// Each bounce halves its velocity and keeps it upwards; a lit one (f59) sheds a small fire near itself every 37th frame.
void FireBombletJr::bounce()
{
    Point3 *v = &f4C;
    f58++;
    float x = v->x;
    float y = v->y;
    float z = v->z;
    x *= 0.5f;
    y *= 0.5f;
    z *= 0.5f;
    v->x = x;
    v->y = y;
    v->z = z;
    if (f4C.z < 0.0f)
        f4C.z = -f4C.z;
    Point3 at;
    at.z = pos.z;
    if (f59) {
        if (cutMode || frameNm % 37 == 0) {
            at.x = pos.x + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            at.y = pos.y + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            new (blockAlloc(sizeof(StaticFire))) StaticFire(at, 240.0f, (unsigned)syncRand() % 3 * 60 + 120, 0.5f);
        }
    }
}

void objectUpdateInGrid(GameObject *o);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
void fxFlyingFire(Point3 *at, Point3 *dir, float a, float b, bool c);

// Flies under gravity (no faster than 7.03 down), tumbling. Bounces off the floor, but dies there when nearly still, and also below f60;
// once it has bounced and falls at full speed it stops looking for the floor. Every 8th frame it burns whatever is in its box.
void FireBombletJr::msg_run()
{
    int dead = 0;
    int hit = 0;
    int done = 0;
    pos += f4C;
    f4C.z += -0.10973197f;
    if (f4C.z < -7.033964f) {
        f4C.z = -7.033964f;
        done = (signed char)f58 != 0;
    }
    objectUpdateInGrid(this);
    f5A += f5C;
    if (!done) {
        float floor = worldFindHeight(world, pos, 4.0f) + radius;
        if (pos.z <= floor) {
            if (sqrtf(lengthSq(f4C)) < 1.0f) {
                dead = 1;
            } else {
                if (floor - pos.z > 18.0f) {
                    f4C.x = -f4C.x;
                    f4C.y = -f4C.y;
                }
                pos.z = floor;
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
                    gameAttackResolver(o, this, 1.0f, 1.0f, 100000, 0, 0, 0x100C040, &d, false);
            }
        }
    }
    if (pos.z < f60)
        dead = 1;
    if (dead) {
        objectAddToDeleteList(this);
    } else {
        fxFlyingFire(&pos, &f4C, (unsigned char)c28, 0.25f, false);
        if (hit)
            f5C = (short)f5C / 2;
    }
}

extern const char D_00477728[]; // "firebomb.lmp"
extern const char D_00477768[]; // "catapult_fireball_hit.anm"
void floorAdd(Point3 pos, short heading, float size, int a, int b);

// The first bounce plays the hit sound; each one slows it down (a lit one more so). When it turns back up off the floor it leaves a scorch
// mark now and then (at most three per thrower, counted in the thrower's first byte), and a lit one (f9D) sheds a fire like its Jr.
void FireBomblet::bounce()
{
    Point3 at;
    if (!f9A)
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00477728, (char *)D_00477768), this, 1.0f);
    f9A++;
    if (f9B)
        f4C *= 0.33f;
    else
        f4C *= 0.5f;
    if (f4C.z < 0.0f) {
        f4C.z = -f4C.z;
        if (f9A != 1 && fAC && *(signed char *)fAC < 3 && (syncRand() & 3) == 0) {
            Point3 p(pos.x, pos.y, fA0 + 1.0f);
            floorAdd(p, syncRand(), 24.0f, 9, 0);
            (*(unsigned char *)fAC)++;
        }
    }
    at.z = fA0;
    if (f9D) {
        if (cutMode || frameNm % 37 == 0) {
            at.x = pos.x + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            at.y = pos.y + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            new (blockAlloc(sizeof(StaticFire))) StaticFire(at, 240.0f, (unsigned)syncRand() % 10 * 60 + 240, 0.5f);
        }
    }
}

// The particles of the unit.
#include "particle.h"
extern ParticleDef sparkParticle asm("sparkParticle_008D62D0");
ParticleDef sparkParticle(295, 195, 111, 149, 226, 11, 14, 24, 4.0f, 6.0f, -3.3f, 2, 1, 0, 0);
