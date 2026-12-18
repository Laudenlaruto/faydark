// Unit main/FireBomblet.
#include "gameobject.h"
#include "light.h"
#include "item.h"
#include "math3d.h"
#include "vec.h"

extern GameObject::resourceMap bombResMap[];
extern const char D_00477758[]; // "frequency"
extern const char D_004860B8[]; // "skydrop"
extern const char D_004860C0[]; // "fireOK"
void objectAddToRunList(GameObject *o);

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring a FireBomb constructor in gameobject.h changes the
// code of Cyclops::Cyclops (214/228, unrelated file), so the declaration and this definition stay out of the build.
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
#endif

int gamePositionVisible(Point3 *p, float range);
void *blockAlloc(int size);
extern const char D_004860C8[]; // "script"

#ifdef NONMATCHING
// NONMATCHING: 174/201 aligned, size 0x32c vs 0x328: the temporaries' stack layout differs (frame 0xF0 vs 0xE0, the
// else branch's Point3 temporaries sit 0x10 higher) and the 1.18/(1/60) literals load into swapped registers.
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
                float r = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y);
                dir.x *= r;
                dir.y *= r;
                Point3 at;
                if (f4E) {
                    Point3 vel;
                    at = pos + Point3(dir.x * 401.0f, dir.y * 401.0f, dir.z);
                    vel.z = -7.03396368f;
                    at.z += 357.0f;
                    vel.x = (pos.x - at.x) * 1.179984927f * 0.01666666567f;
                    vel.y = (pos.y - at.y) * 1.179984927f * 0.01666666567f;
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
#endif

FireBomblet::~FireBomblet() { lightDeactivate(&light); }

#ifdef NONMATCHING
// NONMATCHING: 131/144 aligned, same size: the 13 Light field stores come out in a different order (retail interleaves
// 0x28/0x14/0x20/0xC/0x24/0x12/0x18/0x1C/0x2C/0xA/0xE/0x10/0x16) and the GameObject constructor call fills its delay slot
// with the other of the two argument moves.
// Thrown from `pos` towards `target` (or with a given velocity), glowing orange; `owner` is the thrower.
FireBomblet::FireBomblet(Point3 target, short heading, char *owner, Point3 pos, Point3 *vel, int n)
    : GameObject(pos, bombResMap, 0)
{
    Point3 lp = pos;
    Light *l = &light;
    l->castsFloorLight = 0;
    *(Point3 *)&light.x = lp;
    l->worldRadius = 120.0f;
    l->worldDirZ = 6.944443885e-05f;
    l->worldDirW = 0.0f;
    l->worldCol[0] = 0xFF;
    l->worldCol[1] = 0x80;
    l->worldCol[3] = -0x10;
    l->radius = 120.0f;
    l->intensity = 6.944443885e-05f;
    l->colR = 0xFF;
    l->colG = 0x80;
    l->colB = 0;
    l->f10 = -0x10;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    c28 = 12;
    radius = 12.0f;
    fAC = (int)owner;
    flags = 0x4001;
    if (!vel) {
        f9B = 0;
        f4C.z = 16.0f;
        fA4 = pos.z;
        f4C.x = (target.x - this->pos.x) * 0.267002999782562f * 0.01666666567325592f;
        f4C.y = (target.y - this->pos.y) * 0.267002999782562f * 0.01666666567325592f;
    } else {
        f9B = 1;
        f4C = *vel;
        fA4 = target.z - (this->pos.z - target.z) * 3.0f;
    }
    fAA = 0x269;
    f94 = -1;
    fB0 = -1;
    this->heading = heading - 0x4000;
    f9D = n;
    f98 = 0;
    f99 = 0;
    fA0 = 0;
    f9A = 0;
    fA8 = 0;
    objectAddToRunList(this);
    f9C = 0;
}
#endif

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

#ifdef NONMATCHING
// NONMATCHING: 133/258 aligned, size 0x3d4 vs 0x410, same frame: the random-sphere loop and the base constructor call match;
// from the `dir`/`up` set-up on retail orders the stores, the $s register assignment and the scale loads differently
// (it loads the parent's velocity and the 0.5 constants earlier). Spawned by a FireBomblet at a random point within 5 of it, flung roughly
// along the parent's horizontal direction (rotated by a random heading) at a random fraction of the parent's speed.
FireBombletJr::FireBombletJr(FireBomblet *parent) : GameObject(parent->pos + randomInSphere() * 5.0f, bombResMap, 0)
{
    c28 = 6;
    Point3 dir;
    dir.x = parent->f4C.x;
    dir.y = parent->f4C.y;
    dir.z = 0.0f;
    Point3 up;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    radius = 6.0f;
    flags = 0x4001;
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    heading = parent->heading + (unsigned)syncRand() % 32000 - 0x4000;
    Matrix33 m;
    matIdent(&m);
    matRot(&m, 2, heading);
    matTransform(&f4C, &m, &up);
    float s = len * 0.5f + syncRand() * 0.0000152587890625f * 0.5f;
    f4C.x *= s;
    f4C.z *= s;
    f4C.y *= s;
    if (f4C.x * parent->f4C.x + f4C.y * parent->f4C.y + f4C.z * parent->f4C.z < 0.0f) {
        f4C.x = -f4C.x;
        f4C.y = -f4C.y;
    }
    f58 = 0;
    f5A = 0;
    f4C.z = parent->f4C.z * (syncRand() * 0.0000152587890625f * 0.5f + 0.5f);
    syncRand();
    f60 = parent->fA4;
    f5C = (short)f60;
    f59 = parent->f9D;
    f68 = 1 << (syncRand() & 3);
    objectAddToRunList(this);
}
#endif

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

#ifdef NONMATCHING
// NONMATCHING: 134/231 aligned, size 0x384 vs 0x3b0, same frame: retail keeps `this` in $s0 and `done` in $s1 (ours the other
// way round, which shifts most of the function), schedules the box corner arithmetic in a different order, and the
// attribute loops are the usual unreproduced shape. Flies under gravity (terminal speed -7.03), tumbling; bounces off the
// floor (dies if nearly still, or once below f60); every 8th frame it burns (attack of kind 0x15) whatever is in its box.
void FireBombletJr::msg_run()
{
    Point3 *p = &pos;
    Point3 *v = &f4C;
    int dead = 0;
    int hit = 0;
    int done = 0;
    p->x += v->x;
    p->y += v->y;
    p->z += v->z;
    f4C.z += -0.1097319648f;
    if (f4C.z < -7.03396368f) {
        f4C.z = -7.03396368f;
        done = (signed char)f58 != 0;
    }
    objectUpdateInGrid(this);
    f5A += f5C;
    if (!done) {
        float floor = worldFindHeight(world, pos, 4.0f) + radius;
        if (pos.z <= floor) {
            if (sqrtf(v->x * v->x + v->y * v->y + v->z * v->z) < 1.0f) {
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
            Point3 lo, hi;
            GameObject *list[64];
            lo.x = pos.x - radius;
            lo.y = pos.y - radius;
            lo.z = pos.z - radius;
            hi.x = pos.x + radius;
            hi.y = pos.y + radius;
            hi.z = pos.z + radius;
            objectFindInBox(lo, hi, list, 0x40);
            item::description d;
            for (int n = 0; n < 4; n++) {
                if (d.attributes[n].type == -1 || d.attributes[n].type == 0x15) {
                    d.attributes[n].type = 0x15;
                    d.attributes[n].value = 0;
                    d.attributes[n].v1 = 1;
                    d.attributes[n].v2 = 1;
                    break;
                }
            }
            for (GameObject **o = list; *o; o++) {
                if (*o != this)
                    gameAttackResolver(*o, this, 0.0f, 0.0f, 100000, 0, 0, 0x100C040, &d, false);
            }
        }
    }
    if (pos.z < f60)
        dead = 1;
    if (!dead) {
        fxFlyingFire(&pos, &f4C, 0.0f, (float)(unsigned char)c28, true);
        if (hit)
            f5C /= 2;
    } else {
        objectAddToDeleteList(this);
    }
}
#endif

extern const char D_00477728[]; // "firebomb.lmp"
extern const char D_00477768[]; // "catapult_fireball_hit.anm"
void floorAdd(Point3 pos, short heading, float size, int a, int b);

#ifdef NONMATCHING
// NONMATCHING: 157/188 aligned, size 0x2e0 vs 0x2f0: retail loads the 0.33 constant before the f9B branch and keeps the
// scale in $f3 (loads, then multiplies in place); we pick the constant inside the branches and use $f0.
// The first bounce plays the hit sound; each one slows it down (a lit one less so). When it turns back up off the floor
// it leaves a scorch mark now and then (at most three per thrower, counted in the thrower's first byte), and a lit one
// (f9D) sheds a fire like its Jr.
void FireBomblet::bounce()
{
    if (!f9A)
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00477728, (char *)D_00477768), this, 1.0f);
    f9A++;
    Point3 *v = &f4C;
    float k = !f9B ? 0.5f : 0.3299999833f;
    v->x *= k;
    v->y *= k;
    v->z *= k;
    if (f4C.z < 0.0f) {
        f4C.z = -f4C.z;
        if (f9A != 1 && fAC && *(signed char *)fAC < 3 && (syncRand() & 3) == 0) {
            Point3 p;
            p.x = pos.x;
            p.y = pos.y;
            p.z = fA0 + 1.0f;
            floorAdd(p, syncRand(), 6.0f, 9, 0);
            (*(unsigned char *)fAC)++;
        }
    }
    Point3 at;
    at.z = fA0;
    if (f9D) {
        if (cutMode || frameNm % 37 == 0) {
            at.x = pos.x + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            at.y = pos.y + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            new (blockAlloc(sizeof(StaticFire))) StaticFire(at, 240.0f, (unsigned)syncRand() % 10 * 60 + 240, 0.5f);
        }
    }
}
#endif

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring msg_draw in gameobject.h changes the code of
// Cyclops::Cyclops and Player::msg_hurt (unrelated files), so the declaration and this definition stay out of the build.
// Lit by the ambient light alone, turned by its heading and its tumble.
void FireBomblet::msg_draw()
{
    Matrix34 mat;
    Amb4 amb = D_004860D0[0];
    lightSetAmbientOffset(amb.s);
    lightSetAmbientOnly();
    matIdent(&mat);
    matTrans(&mat, pos.x, pos.y, pos.z);
    matRot(&mat, 2, heading);
    matRot(&mat, 0, fA8);
    modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, 0, fB0, 0, 0);
    lightResetOptionalParams();
}
#endif
