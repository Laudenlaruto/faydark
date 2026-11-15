// main/Prop (props: physical objects in the world, gold, cosmetic props...)
#include "net.h"
#include "gameobject.h"
#include "animationstate.h"
#include "resource.h"
#include "objectlists.h"
#include "trigger.h"
#include "script.h"      // tolower

extern char *neverSave[];

extern char D_00483B70[];       // "fx.lmp"
extern char D_00462388[];       // "inv_drop_coin.anm"
extern char D_00462370[];       // "inv_equip_coin.anm"
extern char D_00483BF8[];       // "message"
void hudGivePlayerGold(int player, Point3 at, int amount);
void objectAddToRunList(GameObject *o);     // not in gameobject.h: new names there shift other files' CSE hashing
void objectAddToSlowRunList(GameObject *o);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void modelResetOptionalParams();

extern ResourceMap goldAnm;     // "fx.lmp", "inv_drop_coin.anm"

// A coin pile of `amt` gold, dropped at pos; it plays its drop animation and stays in the run list until it lands
// (f4C = landed, f50 = the frame it was created on).
Gold::Gold(Point3 pos, int amt) : GameObject(pos, 0, 0)
{
    amount = amt;
    f4C = 0;
    flags |= 0x220C;
    animInitState(&anim);
    f50 = frameNm;
    animAdd(&anim, (AnimationHeader *)goldAnm.get(), 0x204);
    objectAddToRunList(this);
}

// Plays the drop sound on the frame the coin hits the floor, advances its animation and takes it off the run list
// when the animation has finished.
void Gold::msg_run()
{
    if (f4C)
        return;
    if (f50 == frameNm - 0x12)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462388), this, 1.0f);
    animAdvanceAnimation(&anim, &pos, 0, 0);
    if (anim.status & 0x80) {
        f4C = 1;
        objectRemoveFromRunList(this);
    }
}

// Case-insensitive match of `b` against the start of `a` (stops at the end of b): 0 when equal so far, 1 otherwise.
int strticmp(const char *a, const char *b)
{
    while (*b) {
        int c = *a++;
        int d = *b++;
        if (tolower(c) != tolower(d))
            return 1;
    }
    return 0;
}

// Scene lumps that are never saved (always reloaded from the lump): matched case-insensitively against this list.
int neverSaveAlwaysLoadFromLump(char *name)
{
    if (name) {
        for (int i = 0; neverSave[i]; i++) {
            if (strcasecmp(name, neverSave[i]) == 0)
                return 1;
        }
    }
    return 0;
}

// Saves the three resource names (as string-pool ids), the flags, and the height and radius as shorts.
int CosmeticProp::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = objectSaveAddToStringPool(f4C);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f50);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f54);
    buf += 4;
    *(int *)buf = flags;
    buf += 4;
    *(short *)buf = (int)height;
    buf += 2;
    *(short *)buf = (int)radius;
    buf += 2;
    return buf - start;
}

int CosmeticProp::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    f4C = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f50 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f54 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    flags = ((int *)buf)[-1];
    buf += 2;
    height = ((short *)buf)[-1];
    buf += 2;
    radius = ((short *)buf)[-1];
    c29 = (int)height;
    c28 = (int)radius;
    f58 = (int)lumpFindResource(f4C, f50);
    f5C = lumpFindResource(f4C, f54);
    return buf - start;
}

int CosmeticPropAnim::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = objectSaveAddToStringPool(f4C);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f50);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f54);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f58);
    buf += 4;
    *(int *)buf = flags;
    buf += 4;
    *(int *)buf = f94;
    buf += 4;
    *(int *)buf = f90;
    buf += 4;
    *(short *)buf = (int)height;
    buf += 2;
    *(short *)buf = (int)radius;
    buf += 2;
    return buf - start;
}

int CosmeticPropAnim::msg_load(char *buf)
{
    char *start = buf;
    int mode = 1;
    buf += 4;
    f4C = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f50 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f54 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f58 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    flags = ((int *)buf)[-1];
    buf += 4;
    f94 = ((int *)buf)[-1];
    buf += 4;
    f90 = ((int *)buf)[-1];
    buf += 2;
    height = ((short *)buf)[-1];
    buf += 2;
    radius = ((short *)buf)[-1];
    c29 = (int)height;
    c28 = (int)radius;
    f5C = lumpFindResource(f4C, f50);
    f60 = lumpFindResource(f4C, f54);
    if (f94 & 2)
        mode = 4;
    animAdd(&anim, (AnimationHeader *)lumpFindResource(f4C, f58), mode);
    if (f94 & 1)
        animSetToEnd(&anim);
    objectAddToSlowRunList(this);
    return buf - start;
}

Prop::Prop(Point3 at, int c) : GameObject(at, 0, 0)
{
    init(c);
}

CosmeticProp::CosmeticProp(Point3 at, short h) : GameObject(at, 0, 0)
{
    heading = h;
    flags |= 8;
}

CosmeticProp::CosmeticProp(Point3 at, short h, int addFlags, int ht, int r, char *lump, char *res, char *res2)
    : GameObject(at, 0, 0)
{
    flags |= addFlags;
    height = (float)ht;
    radius = (float)r;
    f54 = res2;
    heading = h;
    c28 = r;
    c29 = ht;
    f4C = lump;
    f50 = res;
    f58 = (int)lumpFindResource(f4C, f50);
    f5C = lumpFindResource(f4C, f54);
}

// A shot fired by `owner` (it is linked into the owner's list when there is one); 12 units wide.
Projectile::Projectile(Point3 at, GameObject *owner, resourceMap *res) : GameObject(at, res, 0)
{
    ListHead *list = &f4C;
    list->first = 0;
    flags |= 0x4081;
    f50 = 0;
    radius = 12.0f;
    if (owner)
        listOnewayLink(list, &owner->list00, owner);
}

PushPhysicsProp::PushPhysicsProp(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 0x10;
    objectAddToRunList(this);
    fE8 = pos;
}

CosmeticPropAnim::CosmeticPropAnim(Point3 at, short h) : GameObject(at, 0, 0)
{
    flags |= 8;
    heading = h;
}

CosmeticPropAnim::CosmeticPropAnim(Point3 at, short h, int addFlags, int ht, int r, char *lump, char *res,
                                   char *res2, char *animName, int loopFlags, int unk90)
    : GameObject(at, 0, 0)
{
    f90 = unk90;
    f94 = loopFlags;
    flags |= 8;
    f54 = res2;
    height = (float)ht;
    f58 = animName;
    radius = (float)r;
    heading = h;
    flags |= addFlags;
    c28 = r;
    c29 = ht;
    f4C = lump;
    f50 = res;
    f5C = lumpFindResource(f4C, f50);
    f60 = lumpFindResource(f4C, f54);
    int mode = 1;
    if (f94 & 2)
        mode = 4;
    animAdd(&anim, (AnimationHeader *)lumpFindResource(f4C, f58), mode);
    if (f94 & 1)
        animSetToEnd(&anim);
    objectAddToSlowRunList(this);
}

#include "math3d.h"

// The matrix between wavelet `index` and the next one of the cycle, `t` of the way (only the 2x2 part moves).
void WaveMaker::getWaveletMat(int index, float t, Matrix33 *out)
{
    float *a = (float *)&waves[index];
    float *b = (float *)&waves[(index + 1) % ((int *)f764)[1]];
    out->m[0] = a[0] + (b[0] - a[0]) * t;
    out->m[1] = a[1] + (b[1] - a[1]) * t;
    out->m[3] = a[3] + (b[3] - a[3]) * t;
    float zero = 0.0f;
    float one = 1.0f;
    out->m[4] = a[4] + (b[4] - a[4]) * t;
    out->m[7] = zero;
    out->m[6] = zero;
    out->m[2] = zero;
    out->m[5] = zero;
    out->m[8] = one;
}

extern const char D_00483E48[];     // "%sname"
extern const char D_00483E50[];     // "%s.anm"
extern const char D_00483BA8[];     // "name"
extern const char D_00463070[];     // "%s_%s.anm"

// The animation `name` of an object, looked up in its lump: "<name>name" in its tags gives the file name, else the
// object's own "name" tag gives "<tag>_<name>.anm", else plain "<name>.anm".
void *objectFindAnimation(GameObject *o, char *name)
{
    char path[0xA0];
    char key[0xA0];
    char *lump;
    if (typeid(*o) == typeid(NPC))
        lump = ((NPC *)o)->lumpName;
    else
        lump = (char *)o->resources->id;
    sprintf(key, D_00483E48, name);
    if (o->findTagString(key, 0)) {
        sprintf(path, D_00483E50, o->findTagString(key, 0));
        return lumpFindResource(lump, path);
    }
    if (o->findTagString((char *)D_00483BA8, 0)) {
        sprintf(path, D_00463070, o->findTagString((char *)D_00483BA8, 0), name);
        void *anim = lumpFindResource(lump, path);
        if (anim)
            return anim;
    }
    sprintf(path, D_00483E50, name);
    return lumpFindResource(lump, path);
}

// Point3(x, y, z) (item.h) builds the zero point in the argument's own stack slot, as retail does (no copy).
// A morph between two creatures at the origin; it runs for 150 frames.
ParticleMorphEffect::ParticleMorphEffect(Creature *from, Creature *to) : GameObject(Point3(0.0f, 0.0f, 0.0f), 0, 0)
{
    f4C = frameNm + 0x96;
    flags |= 0x421F;
    f54 = from;
    f58 = to;
    f50 = frameNm;
    objectAddToRunList(this);
}

extern ParticleDef waveTrail;

// The next random fraction in [0, 1) from the object's own generator.
#define OBJ_RAND01() (seed = seed * 0x19660D + 0x3C6EF35F, (float)(int)(seed >> 16) * (1.0f / 65536.0f))

void matRot(Matrix33 *m, int axis, short angle);
extern ParticleDef waveMainParticle;
extern ParticleDef waveMainAlternate;
extern ParticleDef waveRandomFoam;
extern float D_0047FE38, D_0047FE3C, D_0047FE40;    // random spread, offset and length of the wave's direction
extern float D_0047FE44;                            // spread of the crest particles
extern float D_0047FE48, D_0047FE4C, D_0047FE50;    // crest lift, its vertical spread, the ripple strength

int gameLineGet(char *name);
GameLine *gameLineGetPtr(int index);
extern char D_00483E28[];               // "wave"
extern unsigned char range[];           // per wavelet: how far it travels before it meets land, in steps of 24
extern int splashInfoBits[];            // one bit per wavelet type: set for the big splash
extern float D_0047FDF0;

#ifdef NONMATCHING
// 117/369 aligned, 156 bytes smaller than retail (0x53c against 0x5d8): first draft of the logic, the vector helpers
// (cross product, rsqrt normalise) are probably inline functions in the original. The waves follow the level's "wave" line: for every segment a rotation
// matrix (the segment's direction, the downhill normal and up), then one wavelet every 17 units along it, each marched
// in steps of 24 along its own direction until the ground rises above the water by 4 (its range) and flagged in
// splashInfoBits when that ground is more than 12 above the water (a wall rather than a beach).
WaveMaker::WaveMaker(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    Point3 up(0.0f, 0.0f, 1.0f);
    Point3 axis(0.0f, -1.0f, 0.0f);
    int total = 0;
    objectAddToRunList(this);
    flags |= 1;
    f764 = gameLineGetPtr(gameLineGet(D_00483E28));
    Point3 start = f764->points[0].pos;
    start.z = worldFindHeight(world, start, 32.0f);
    worldCheckForWater(world, start, 32.0f, &f760);
    for (int i = 0; i < f764->count; i++) {
        Point3 *n = &f764->points[i].normal;
        Point3 side;
        side.x = n->y * up.z - n->z * up.y;
        side.y = n->z * up.x - n->x * up.z;
        side.z = n->x * up.y - n->y * up.x;
        Point3 u = side;
        float inv = 1.0f / sqrtf(u.x * u.x + u.y * u.y + u.z * u.z);
        u.x *= inv;
        u.y *= inv;
        u.z *= inv;
        float *w = (float *)&waves[i];
        w[0] = u.x;
        w[1] = u.y;
        w[2] = u.z;
        w[3] = -f764->points[i].normal.x;
        w[4] = -f764->points[i].normal.y;
        w[5] = -f764->points[i].normal.z;
        w[6] = up.x;
        w[7] = up.y;
        w[8] = up.z;
    }
    int segments = f764->count - (f764->closed == 0);
    memset(splashInfoBits, 0, 0x1F8);
    for (int i = 0; i < segments; i++) {
        float t = 0.0f;
        GameLinePoint *pt = &f764->points[i];
        Point3 a = pt->pos;
        Point3 step;
        step.x = pt->dir.x * 17.0f;
        step.y = pt->dir.y * 17.0f;
        step.z = pt->dir.z * 17.0f;
        if (pt->length >= 0.0f) {
            do {
                Matrix33 m;
                getWaveletMat(i, t / pt->length, &m);
                Point3 v;
                matTransform(&v, &m, &axis);
                range[total] = 0;
                v.x *= 24.0f;
                v.y *= 24.0f;
                v.z *= 24.0f;
                Point3 q = a;
                for (;;) {
                    float ground = worldFindHeight(world, q, 8.0f);
                    if (!(f760 - ground < 4.0f)) {
                        range[total]++;
                        q.x += v.x;
                        q.y += v.y;
                        q.z += v.z;
                        if (range[total] < 0xFF)
                            continue;
                    } else if (ground - f760 > 12.0f) {
                        splashInfoBits[total >> 5] |= 1 << (total & 31);
                    }
                    break;
                }
                if (range[total] == 0xFF)
                    range[total] = 0;
                t += 17.0f;
                total++;
                a.x += step.x;
                a.y += step.y;
                a.z += step.z;
            } while (t <= pt->length);
        }
    }
    f75C = (int)((float)total * D_0047FDF0);
    f756 = 0x4A8;
    f758 = 0;
}
#endif

#ifdef NONMATCHING
// 315/468 aligned, 56 bytes smaller than retail (0x718 against 0x750): retail keeps the loop angle in memory (its own
// call to matRot takes a constant built with lui/sra), holds 5/34/36 in f26/f25/f24 across the loop, has the zero of
// vel.z in a register (f23, loaded from the stack slot) and walks p through two address registers (s7, fp). The
// flags test is nested ifs because retail does not merge the 0x20 and 1 masks. One wavelet crest: turns the wave's direction by the current angle, pushes
// the creatures in front of it, then walks the full circle in steps of 0x2BB2 spraying trail particles below the water
// line and crest particles above it; every 32 frames it ripples the water.
void WaveMaker::doWavelet(Point3 *at, Matrix33 *m, int phase)
{
    Point3 vel, pos, p;
    Point3 dir;
    Point3 loc;
    Point3 fwd;
    loc.x = 0.0f;
    loc.y = ((OBJ_RAND01() * D_0047FE38) + D_0047FE3C) * -15.0f;
    loc.z = 0.0f;
    fwd.x = 0.0f;
    fwd.y = D_0047FE40;
    fwd.z = 0.0f;
    matTransform(&dir, m, &fwd);
    matRot(m, 0, f754);
    if (!((frameNm + phase) & 0xF)) {
        Point3 lo, hi;
        GameObject *found[64];
        lo.x = at->x - 12.0f;
        lo.y = at->y - 12.0f;
        lo.z = at->z - 60.0f;
        hi.x = lo.x;
        hi.y = at->y + 12.0f;
        hi.z = at->z + 10.0f;
        objectFindInBox(lo, hi, found, 0x40);
        for (int i = 0; found[i]; i++) {
            GameObject *o = found[i];
            if (o->flags & 0x20) {
                if (!(o->flags & 1)) {
                    if (at->z - o->pos.z > 12.0f) {
                        Creature *c = (Creature *)o;
                        c->slideSpeed = 82.0f;
                        c->hurtDir = iatan2(dir.y + (OBJ_RAND01() - 0.5f) * 0.25f,
                                            dir.x + (OBJ_RAND01() - 0.5f) * 0.25f);
                    }
                }
            }
        }
    }
    vel.z = 0.0f;
    for (int a = 0; a <= 0xFFFF; a += 0x2BB2) {
        matTransform(&p, m, &loc);
        Point3 q;
        q.x = p.x + at->x;
        q.y = p.y + at->y;
        q.z = p.z + at->z;
        p = q;
        if (p.z < f760) {
            vel.x = (OBJ_RAND01() - 0.5f) * 5.0f;
            vel.y = (OBJ_RAND01() - 0.5f) * 5.0f;
            pos.x = p.x - dir.x * 34.0f + (OBJ_RAND01() - 0.5f) * 36.0f;
            pos.y = p.y - dir.y * 34.0f + (OBJ_RAND01() - 0.5f) * 36.0f;
            pos.z = f760;
            P_AddParticle(&waveTrail, &pos, &vel, 0.0f);
        } else if ((seed = seed * 0x19660D + 0x3C6EF35F, (seed >> 16) & 1)) {
            Point3 up, w;
            up.x = vel.z;
            up.y = vel.z;
            up.z = (float)-f756 * 15.0f * D_0047FE48;
            matTransform(&w, m, &up);
            w.x = w.x + dir.x + (OBJ_RAND01() - 0.5f) * D_0047FE44;
            w.y = w.y + dir.y + (OBJ_RAND01() - 0.5f) * D_0047FE44;
            w.z = w.z + dir.z + (OBJ_RAND01() - 0.5f) * D_0047FE44 * D_0047FE4C;
            if (w.z < -2.0f)
                w.z = -2.0f;
            seed = seed * 0x19660D + 0x3C6EF35F;
            if ((seed >> 16) & 0xFF)
                P_AddParticle(&waveMainParticle, &p, &w, 0.0f);
            else
                P_AddParticle(&waveMainAlternate, &p, &w, 0.0f);
            seed = seed * 0x19660D + 0x3C6EF35F;
            if (!((seed >> 16) & 0x1FF)) {
                w.x = dir.x;
                w.y = dir.z;
                w.z = OBJ_RAND01() * 10.0f + 2.0f;
                P_AddParticle(&waveRandomFoam, &p, &w, 0.0f);
            }
        }
        matRot(m, 0, 0x2BB2);
    }
    if (!((frameNm + phase) & 0x1F)) {
        pos.x = at->x - dir.x;
        pos.y = at->y - dir.y;
        pos.z = at->z - dir.z;
        worldPerturbWater(world, *at, D_0047FE50, 24.0f);
    }
}
#endif

// A splash of particles where a wavelet bounces off a wall: moving a little at random, around the point.
void WaveMaker::doWaveletReflection(Point3 *at)
{
    Point3 vel;
    Point3 p = *at;
    float zero = 0.0f;
    vel.z = zero;
    vel.x = (OBJ_RAND01() - 0.5f) * 5.0f;
    vel.y = (OBJ_RAND01() - 0.5f) * 5.0f;
    p.x += (OBJ_RAND01() - 0.5f) * 36.0f;
    p.y += (OBJ_RAND01() - 0.5f) * 36.0f;
    P_AddParticle(&waveTrail, &p, &vel, zero);
}

#ifdef NONMATCHING
// 97/152 aligned, same size. The logic is right (five random draws per particle, the splash kind from splashInfoBits).
// An ascending `for (i = 0; i < count; i++)` gives retail's reversed loop (decrement ahead of the body, test at the
// end), `off.x` and `pos.x` written through pointers (retail addresses them with s7/s6) and pos.z = at->z + lift (not
// off.z) the rest of the shape; what is left is float/integer register numbering and the order of the five LCG steps
// (rasolve: 112/152, partial, no exact).
extern ParticleDef waveSplashBig;
extern ParticleDef waveSplashSmall;
extern int splashInfoBits[];        // one bit per wavelet type: set for the big splash

// The splash where a wavelet of the given type hits something: 56 particles of the big kind, 28 of the small one.
void WaveMaker::doWaveletCollision(Point3 *at, int type)
{
    ParticleDef *def;
    float lift, speed;
    int count;
    int word = type >> 5;
    int mask = 1 << (type & 31);
    if (splashInfoBits[word] & mask) {
        def = &waveSplashBig;
        speed = 38.0f;
        lift = 9.0f;
        count = 0x38;
    } else {
        def = &waveSplashSmall;
        speed = 15.0f;
        lift = 2.0f;
        count = 0x1C;
    }
    Point3 vel;
    Point3 shown;
    Point3 pos;
    Point3 off;
    Point3 *poff = &off;
    Point3 *ppos = &pos;
    for (int i = 0; i < count; i++) {
        poff->x = (OBJ_RAND01() - 0.5f) * 25.0f;
        off.y = (OBJ_RAND01() - 0.5f) * 25.0f;
        off.z = lift;
        vel.x = (OBJ_RAND01() - 0.5f) * 15.0f;
        vel.y = (OBJ_RAND01() - 0.5f) * 15.0f;
        vel.z = OBJ_RAND01() * speed;
        pos.y = at->y + off.y;
        ppos->x = at->x + poff->x;
        pos.z = at->z + lift;
        shown = pos;
        P_AddParticle(def, &shown, &vel, 0.0f);
    }
}
#endif

// Draws the model (f4C, texture f50); for a few frames after being poked it is lit up (ambient offset 0x20 in the last
// slot).
void Prop::msg_draw()
{
    if (!(f140 & 1))
        matMakeTransYaw(&f110, pos, heading + 0x4000);
    if (frameNm - 3 < f104) {
        short offset[4] = {0, 0, 0, 0};
        offset[3] = 0x20;
        lightSetAmbientOffset(offset);
    }
    modelDraw((_modelHeader *)f4C, (_texture *)f50, 1, pos, &f110, 0, fE8, 0, 0);
    if (frameNm - 3 < f104)
        lightResetOptionalParams();
}

// Common set-up of a prop from its `c` flags: 1/8/0x10 give a random start velocity (fFC) of growing strength, 0x10 also
// a random upward speed (f30), 0x20/0x40 only an upward speed; 0x100/0x200/0x2000/0x4000/0x10000 set draw bits in f140;
// 0x80 makes it static (taken off the run list unless it moves); a level flag halves everything.
void Prop::init(int c)
{
    flags |= 0x1809;
    objectUpdateInGrid(this);
    radius = 4.0f;
    if (c & 0x100) {
        f140 |= 2;
        flags |= 0x4000;
    }
    if (c & 0x200)
        f140 |= 4;
    if (c & 1) {
        fFC.x = (OBJ_RAND01() - 0.5f) * 124.0f;
        fFC.y = (OBJ_RAND01() - 0.5f) * 124.0f;
    }
    if (c & 8) {
        fFC.x = (OBJ_RAND01() - 0.5f) * 224.0f;
        fFC.y = (OBJ_RAND01() - 0.5f) * 224.0f;
    }
    if (c & 0x10) {
        fFC.x = (OBJ_RAND01() - 0.5f) * 324.0f;
        fFC.y = (OBJ_RAND01() - 0.5f) * 324.0f;
        f30 = OBJ_RAND01() * 480.0f;
    }
    if (c & 0x20)
        f30 = OBJ_RAND01() * 30.0f + 130.0f;
    if (c & 0x40)
        f30 = OBJ_RAND01() * 60.0f + 260.0f;
    if (c & 2)
        f10C = 0x7D0;
    objectAddToRunList(this);
    f10E = (c & 0x8000) ? 0x7FFF : 0xB4;
    if (c & 0x2000)
        f140 |= 8;
    else if (c & 0x4000)
        f140 |= 0x10;
    if (c & 0x10000)
        f140 |= 0x20;
    if (c & 0x80) {
        f10E = 0;
        f140 |= 1;
        if (!(f140 & 2))
            objectRemoveFromRunList(this);
    }
    if (levelFlags & 0x100) {
        float v = f30;
        if (v > 400.0f) {
            f30 = 400.0f;
            v = 400.0f;
        }
        f30 = v * 0.25f;
        Point2 *q = &fFC;
        q->x = q->x * 0.5f;
        q->y = q->y * 0.5f;
    }
}

int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);
short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a);
void P_ExtendTrail(int id, Point3 at);

extern char D_00462098[];       // the launch sound of kind 2
extern char D_004620B0[];       // ... of kind 1
extern char D_004620C8[];       // ... of kind 5
extern char D_004620E0[];       // ... of kind 6
extern const float D_0047FCFC;  // the light's intensity
extern const float D_0047FD00;  // life of the trail of a plain missile

#ifdef NONMATCHING
// Draft, 169/330 aligned, 88 bytes short. As in the AnimatedMissile constructor below, retail has the Projectile
// constructor expanded inline (we call 0x153FD0), which shifts every register of the rest; the item effect test
// (getAttribute 0x18/0x16/0x15) is three inlined loops there. A thrown weapon / spell missile of `kind` (0..6): the Projectile constructor (inline in retail)
// is followed by the five hit slots, a light (orange; blue for kinds 5 and 6, off for 0 and 3), the launch sound of the
// kind, and for kind 0 a particle trail unless the item (desc) has one of the effects 0x15/0x16/0x18; a..f are the
// parameters fD4..fE8, shot the voice played at the start (fF0), hit the one kept for the impact (f1B8).
MissileWeapon::MissileWeapon(int kind, _modelHeader *model, _texture *tex, Point3 at, Point3 dir, int h,
                             Creature *owner, _vagHeader *shot, _vagHeader *hit, int a, int b, int c, int d, int e,
                             int f, item::description *desc)
    : Projectile(at, owner, 0)
{
    for (int i = 0; i < 5; i++)
        hitSet.hits[i].list.first = 0;
    f124.first = 0;
    light.castsFloorLight = 0;
    f1AC = dir;
    light.f10 = -0x20;
    light.worldCol[3] = -0x20;
    light.worldRadius = 168.0f;
    light.worldDirZ = D_0047FCFC;
    light.radius = 168.0f;
    light.intensity = D_0047FCFC;
    light.worldDirW = 0;
    light.colR = 0xFF;
    light.colG = 0x9B;
    light.colB = 0;
    light.worldCol[0] = 0xFF;
    light.worldCol[1] = 0x9B;
    light.worldCol[2] = 0;
    light.mode = 0;
    lightAdd(&light);
    c28 = 0x48;
    fFE = 0;
    fFC = 0;
    fFA = 0;
    fD0 = kind;
    if (kind == 5 || kind == 6) {
        light.colR = 0;
        light.colG = 0x9B;
        light.colB = 0xFF;
        light.worldCol[0] = 0;
        light.worldCol[1] = 0x9B;
        light.worldCol[2] = 0xFF;
    }
    switch (fD0) {
    case 2:
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462098), this, 1.0f);
        break;
    case 1:
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620B0), this, 1.0f);
        break;
    case 5:
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620C8), this, 1.0f);
        break;
    case 6:
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620E0), this, 1.0f);
        break;
    }
    if (fD0 == 0 || fD0 == 3)
        lightDeactivate(&light);
    int hasEffect = 0;
    if (desc && desc->entry && (getAttribute(desc, 0x18) || getAttribute(desc, 0x16) || getAttribute(desc, 0x15))) {
        trail = 0;
        hasEffect = 1;
    }
    if (!hasEffect && fD0 == 0 && !(levelFlags & 0x100)) {
        trail = P_StartTrail(1, 0x7A, D_0047FD00, 0x80, 0x80, 0x80, 0x80, 0x20);
        P_ExtendTrail(trail, pos);
    }
    fD4 = a;
    fD8 = b;
    fDC = c;
    fE0 = d;
    fE4 = e;
    fE8 = f;
    f1AC = dir;
    fCC = 0;
    fF8 = 1;
    heading = h;
    f1BC = (int)model;
    f1C0 = (int)tex;
    f128 = (int)desc;
    flags |= 0x4001;
    fEC = frameNm + 300;
    fF4 = 0;
    objectAddToRunList(this);
    fCD = 1;
    if (shot)
        fF0 = soundPlaySound(shot, &pos, 1.0f, 1.0f, 0.0f);
    else
        fF0 = 0;
    f1B8 = (int)hit;
}
#endif

#ifdef NONMATCHING
// Draft, 15/95 aligned: retail has the Projectile constructor (list init, flags 0x4081, radius 12, the owner link)
// expanded inline between the GameObject constructor and the vtable stores, as for the ParticleProp constructor (an
// inline `Projectile` constructor would also leave its out-of-line copy to the decompiled 0x153FD0 function).
// A shot with an animated model: it flies along `dir` (f60) for 300 frames (f58 = expiry), playing `shot` at its start
// (f5C = the voice) and keeping `hit` (f6C) for the impact.
AnimatedMissile::AnimatedMissile(resourceMap *res, Point3 at, Point3 dir, int h, Creature *owner, _vagHeader *shot,
                                 _vagHeader *hit)
    : Projectile(at, owner, res)
{
    f60 = dir;
    f54 = 0;
    flags |= 1;
    heading = h;
    f58 = frameNm + 300;
    if (shot)
        f5C = soundPlaySound(shot, &pos, 1.0f, 1.0f, 0.0f);
    else
        f5C = 0;
    f6C = (int)hit;
}
#endif

void soundPan2D(int voice, Point3 *at, float pan);

extern const char D_00462078[];     // "foly_wtrsplash_sml%d.anm"
extern const float D_0047FCF0;      // 1 / 60
extern const float D_0047FCF4;      // 0.1
extern const float D_0047FCF8;      // 0.2

#ifdef NONMATCHING
// Draft, 160/268 aligned, 0x3C bytes short, same frame: the shape (grid update, water test, back-off loop, splash, box
// query and overlap tests) is retail's. Retail reaches pos, delta and the step d through pointer registers (s0/s2, s4,
// s3) and keeps 2.0f in $f22; with `Point3 *p = &pos` style pointers we get 175/268 but a frame 16 bytes too big.
// Moves the shot by delta (a velocity per second) and reports what it ran into: 1 when it ended up under the
// floor (it is then moved back along its path until it is above it again, and splashes the first time it enters
// water), plus 2 when it overlaps another object (both get a collision message; the one that fired it is skipped).
int Projectile::move(Point3 delta)
{
    int result = 0;
    delta.x *= D_0047FCF0;
    delta.y *= D_0047FCF0;
    delta.z *= D_0047FCF0;
    pos.x += delta.x;
    pos.y += delta.y;
    pos.z += delta.z;
    objectUpdateInGrid(this);
    int below = pos.z < worldFindHeight(world, pos, radius);
    if (below) {
        float step = D_0047FCF4;
        float t = step;
        Point3 back;
        result = 1;
        do {
            Point3 d;
            d.x = delta.x * t;
            d.y = delta.y * t;
            d.z = delta.z * t;
            back.x = pos.x - d.x;
            back.y = pos.y - d.y;
            back.z = pos.z - d.z;
            int above = worldFindHeight(world, back, radius) <= back.z;
            if (above)
                break;
            t += step;
        } while (t < 2.0f);
        pos = back;
        if (!f50) {
            if (worldCheckForWater(world, pos, 12.0f, 0)) {
                f50 = 1;
                seed = seed * 0x19660D + 0x3C6EF35F;
                char name[0x50];
                sprintf(name, D_00462078, 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, name), this, D_0047FCF8);
                worldPerturbWater(world, pos, 700.0f, 24.0f);
            }
        }
    }
    Point3 lo;
    Point3 hi;
    lo.x = pos.x - radius;
    lo.y = pos.y - radius;
    lo.z = pos.z;
    hi.x = pos.x + radius;
    hi.y = pos.y + radius;
    hi.z = pos.z + 12.0f;
    GameObject *owner = 0;
    if (f4C.first)
        owner = (GameObject *)f4C.first->object;
    GameObject *found[256];
    objectFindInBox(lo, hi, found, 256);
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (o->flags & 0x201)
            continue;
        if (o == this || o == owner)
            continue;
        if (o->pos.z + o->height < pos.z)
            continue;
        if (pos.z + height < o->pos.z)
            continue;
        Point3 diff;
        diff.x = pos.x - o->pos.x;
        diff.y = pos.y - o->pos.y;
        float reach = radius + o->radius;
        if (diff.x * diff.x + diff.y * diff.y < reach * reach) {
            result |= 2;
            o->msg_collision(this);
            msg_collision(o);
        }
    }
    return result;
}
#endif

// Flies the shot and ends it on impact (f58 = 0 makes it expire at once): `move` says what it hit (1 the floor,
// 2 something else, which only counts when f54 is set); the hit effect is the one the class names in vtable slot 0x88.
void AnimatedMissile::msg_run()
{
    animAdvanceAnimation(&anim, &pos, 0, 0);
    f60.z -= 10.0f;
    int r = move(f60);
    if (r == 0) {
    } else if (r == 2 && f54) {
        f58 = 0;
        addEffect(hitEffect(), pos);
        if (f6C)
            soundPlaySound((_vagHeader *)f6C, &pos, 1.0f, 1.0f, 0.0f);
    } else if (r == 1) {
        f58 = 0;
        float t = worldFindStandHeight(world, pos, 0.0f);
        if (pos.z < t)
            pos.z = t;
        addEffect(hitEffect(), pos);
        if (f6C)
            soundPlaySound((_vagHeader *)f6C, &pos, 1.0f, 1.0f, 0.0f);
    }
    if (f5C)
        soundPan2D(f5C, &pos, 1.0f);
    if (frameNm >= f58 && this)
        delete this;
}

extern const float D_0047FD38;     // 1 / 60
extern const float D_0047FD3C;      // 0.001
extern const float D_0047FD40;      // 27 (gravity)
extern const float D_0047FD44;      // 1 / 60
extern const float D_0047FD48;      // 0.98
extern const float D_0047FD4C;      // -0.1
extern const float D_0047FD50;      // 0.4
extern const float D_0047FD54;      // 0.1

#ifdef NONMATCHING
// Draft, 159/195 aligned, 8 bytes short (retail keeps 0.001 in $f22 and 0 in $f21 across the whole body; ours has them
// the other way round: rasolve says `zero` must be allocated first, 165/195 that way; retail also adds the clipped
// step with three loads before the stores). A tossed prop flies by its velocity (fFC, f30), slides along walls, bounces on the floor
// and, when its timer (f10E) runs out, is taken off the run list or sinks into the ground and is deleted.
void Prop::msg_run()
{
    if (!(f140 & 1)) {
        float fx = fFC.x * 0.016666666f;
        float fy = fFC.y * 0.016666666f;
        float zero = 0.0f;
        float eps = 0.001f;
        Point3 step;
        step.x = fx;
        step.y = fy;
        step.z = zero;
        if (eps < fx * fx + fy * fy) {
            Point3 n;
            float t = worldClipMotion(world, pos, step, radius, 1, &n);
            step.x = step.x * t;
            step.y = step.y * t;
            step.z = step.z * t;
            pos.x = pos.x + step.x;
            pos.y = pos.y + step.y;
            pos.z = pos.z + step.z;
            objectUpdateInGrid(this);
            if (t < 1.0f) {
                float k = eps - (n.x * fFC.x + n.y * fFC.y);
                if (zero < k) {
                    fFC.y = fFC.y + n.y * k * 1.5f;
                    fFC.x = fFC.x + n.x * k * 1.5f;
                }
            }
        }
        float floorZ = f108 + worldFindStandHeight(world, pos, radius);
        f30 = f30 - 26.999999f;
        pos.z = pos.z + f30 * 0.016666666f;
        if (pos.z <= floorZ && f30 <= 0.0f) {
            fFC.x = fFC.x * 0.98f;
            fFC.y = fFC.y * 0.98f;
            pos.z = floorZ;
            if (f30 < (-0.1f))
                f30 = -f30 * 0.4f;
            else
                f30 = 0.0f;
        }
        heading += f10C;
        f10C -= 10;
        if ((short)f10C < 0)
            f10C = 0;
    }
    f10E--;
    if (f10E <= 0 && !(f140 & 1)) {
        f140 |= 1;
        if (!(f140 & 2)) {
            objectRemoveFromRunList(this);
            return;
        }
    }
    if (f10E < -60) {
        pos.z = pos.z - 0.1f;
        f110.m[11] = f110.m[11] - 0.1f;
        if (f10E < -300)
            delete this;
    }
}
#endif

extern const char D_00462190[];     // "game_butn_cantdo.anm"
extern const char D_004621A8[];     // "inv_equip_mdwp_wd.anm"
extern const char D_004621C0[];     // "inv_equip_chain.anm"
extern const char D_004621D8[];     // "inv_equip_mdwp_mtl.anm"
extern const char D_004621F0[];     // "inv_equip_leather.anm"
extern const char D_00462208[];     // "inv_equip_cloth.anm"
extern const char D_00462220[];     // "inv_equip_potion.anm"
extern const char D_00462238[];     // "inv_equip_jewelry.anm"
extern const char D_00462250[];     // "*gotItemNotify"
int playerGetFeatRank(int who, long long feat);
void addItemToInventory(int who, item::description *d, int count);
void playerRecomputeWeight(int who);
void playerPlaySound(int who, int sound);

// Picks an item up for a player if its page has room and the weight fits (cloaks weigh half for a player with the
// feat 0x10000): plays the equip sound of the item's material, notifies the script and adds it. Otherwise the
// "can't do" sound; returns whether the item was taken.
int playerMaybeGetItem(int who, item::description *d)
{
    float scale = 1.0f;
    if (d->entry->armorKind == 8) {
        if (playerGetFeatRank(who, 0x10000))
            scale = 0.5f;
    }
    float weight = item::getWeight(d) * scale;
    if (player[who].pages[d->entry->category].used + 1 >= 0x40) {
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, (char *)D_00462190), 0, 1.0f);
        return 0;
    }
    if (player[who].carry.maxWeight >= player[who].carry.weight + weight) {
        char anim[64];
        long long f = d->flags;
        if (f & 0x800000)
            sprintf(anim, D_004621A8);
        else if (f & 0x200000)
            sprintf(anim, D_004621C0);
        else if (f & 0x40000)
            sprintf(anim, D_004621D8);
        else if (f & 0x100000)
            sprintf(anim, D_004621F0);
        else if (f & 0x80000)
            sprintf(anim, D_00462208);
        else if (f & 0x1000000)
            sprintf(anim, D_00462220);
        else if (f & 0x4000000)
            sprintf(anim, D_00462238);
        else if (f & 0x2000000)
            sprintf(anim, D_00462238);
        else if (f & 0x10000000)
            sprintf(anim, D_00462238);
        else
            sprintf(anim, D_00462238);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, anim), player[who].creature, 1.0f);
        scriptStart((char *)D_00462250);
        addItemToInventory(who, d, 1);
        playerRecomputeWeight(who);
        return 1;
    }
    playerPlaySound(who, 0);
    return 0;
}

extern const float D_0047FD34;     // a distance larger than any in the level

#ifdef NONMATCHING
// 93/137 aligned, same size: the logic, the stack layout of the temporaries and the calls are retail's. Retail keeps
// the nearest index in memory (sw s1,0x50(sp)), `maxWeight` in $f20 and `best` in $f21 (ours the other way round;
// rasolve: `maxWeight` first, 100/137) and saves one callee-saved register fewer (frame 0xD0 against our 0xB0).

// Which shadow point of the target's model is nearest to this missile, among those whose shadow value is at least
// 3/4 of the model's largest (the points that matter most); 0 when the target has no model or no points.
int MissileWeapon::findClosestShadowBall(GameObject *target)
{
    if (!target)
        return 0;
    Creature *c = (Creature *)target;
    _modelHeader *model = c->getModel();
    int n = 0;
    if (model)
        n = modelGetNmShadowPoints(model);
    if (!n)
        return 0;
    float maxWeight = 0.0f;
    float best = 1e+8f;
    int bestIndex = 0;
    Point3 p;
    float w;
    for (int i = 0; i < n; i++) {
        modelGetShadowPos(model, &c->animation, c->pos, c->heading, i, &p, &w, 0, c->speedScale);
        if (maxWeight < w)
            maxWeight = w;
    }
    for (int i = 0; i < n; i++) {
        modelGetShadowPos(model, &c->animation, c->pos, c->heading, i, &p, &w, 0, c->speedScale);
        if (w < maxWeight * 0.75f)
            continue;
        float d = sqrtf(distSq(&pos, &p));
        if (d < best) {
            bestIndex = i;
            best = d;
        }
    }
    return bestIndex;
}
#endif

struct fxWeaponState;
void fxRunWeapon(item::description *d, _modelHeader *m, fxWeaponState *st, Point3 at, short heading, _modelHeader *m2,
                 AnimationState *a, float f0, int i0, int i1, float f1, Matrix34 *mat);
void matRot(Matrix34 *m, int axis, short angle);
void matScale(Matrix34 *m, float x, float y, float z);
extern char modelClippingOn;
struct AmbientOffset {
    short v[4];
};
struct SparkColor {
    int r, g, b, a;
};
extern AmbientOffset D_00483B78[];      // the ambient offset of a missile
extern SparkColor D_00462180[];         // the color of its sparkles
extern float D_0047FD28;        // sparkle trail: step of the first point
extern float D_0047FD2C;        // the spacing of the sparkles
extern float D_0047FD30;

#ifdef NONMATCHING
// 304/307 aligned, same size: three instructions differ in the set-up of the sparkle loop: retail takes the address of
// `at` into s3 before zeroing the counter in s1 and stores the first coordinate of the preliminary `at` through s3
// (we store it relative to sp, with s1 first). Declaration order of i and at, `for (; ...)`, ++i and permuter runs did
// not change it (D_0047FD28/2C/30 must be non-const floats: retail reloads them in the loop; the colour and ambient
// blocks are structs, copied with ldl/ldr).
// A missile: its matrix (spun by fFA..fFE when set), the ambient light, then either the model of the object it
// follows (its shadow position used as the origin) or the weapon effect; the model is drawn and, for kinds 2, 5 and 6
// with nothing followed, ten sparkles trail behind it.
void MissileWeapon::msg_draw()
{
    Matrix34 mat;
    matMakeTransYawScale(&mat, pos, heading, 1.0f);
    modelClippingOn = 1;
    if (fFA)
        matRot(&mat, fFE, fFC);
    modelSetHalo(0, 0);
    AmbientOffset amb = D_00483B78[0];
    if (levelFlags & 0x100) {
        amb.v[0] = 0x28;
        amb.v[1] = 0x28;
        amb.v[2] = 0x28;
        amb.v[3] = 0x3C;
    }
    lightSetAmbientOffset(amb.v);
    if (f124.first) {
        Creature *c = (Creature *)f124.first->object;
        _modelHeader *model = c->getModel();
        if (model) {
            Point3 origin;
            Matrix33 rot;
            modelGetShadowPos(model, &c->animation, c->pos, c->heading, fF4, &origin, 0, &rot, c->speedScale);
            matMul(&rot, &rot, (Matrix33 *)&f100);
            matMakeTransYaw(&mat, origin, 0);
            matMul(&mat, &rot, &mat);
            matTrans(&mat, 0.0f, -24.0f, 0.0f);
            matScale(&mat, 3.0f, 1.0f, 3.0f);
        }
    }
    if (!f124.first) {
        item::description *d = (item::description *)f128;
        if (d && *(int *)d) {
            if (fF8) {
                fF8 = 0;
                fxRunWeapon(d, (_modelHeader *)f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 0.0f, 0, 0, 1.0f, &mat);
            } else {
                fxRunWeapon(d, (_modelHeader *)f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 1.0f, 1, 0, 1.0f, &mat);
            }
        }
    }
    modelDraw((_modelHeader *)f1BC, (_texture *)f1C0, 1, pos, &mat, 0, -1, 0, 0);
    lightResetOptionalParams();
    modelResetOptionalParams();
    if (!f124.first) {
        int kind = fD0;
        if (kind == 2 || kind == 5 || kind == 6) {
            SparkColor color = D_00462180[0];
            if (kind != 2) {
                color.r = 50;
                color.g = 100;
                color.b = 255;
                color.a = 128;
            }
            if (kind == 0 || kind == 3)
                color.a = 0;
            int i;
            Point3 at;
            at.x = pos.x + f1AC.x * D_0047FD28;
            at.y = pos.y + f1AC.y * D_0047FD28;
            at.z = pos.z + f1AC.z * D_0047FD28;
            for (i = 0; i < 10; i++) {
                float t = D_0047FD30 - i * D_0047FD2C;
                at.x = pos.x + f1AC.x * t;
                at.y = pos.y + f1AC.y * t;
                at.z = pos.z + f1AC.z * t;
                int a = color.a;
                if (a > 128)
                    a = 128;
                P_FaceSprite(at, 5.0f, (float)(5000 - i * 200) + isin(frameNm << 10) * 250.0f, color.r, color.g,
                             color.b, a, haloTexture1, (short)(frameNm << 9), 3);
            }
        }
    }
}
#endif

#include "monsters.h"

// The dodge skill as far as the missile's collision needs it (skill.h cannot be included next to creature.h: both
// declare Spell). Its vptr is at 0x60; vfn11 is the virtual at vtable slot 0x60.
class SkillDodge {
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
    virtual int vfn11(int a, int b);
    float getDeflectionChance(int level);
};

// A player character, as far as the missile's collision needs it.
class Player : public Creature {
public:
    int slot;                   // 0x3C0
    void playerBlockSparks(int hit);
};
int playerGetSkillRank(int player, int skill);
void matIdent(Matrix33 *m);
extern SkillDodge *skills[];    // skills[2] is the dodge skill

#ifdef NONMATCHING
// Draft, 203/328 aligned, 8 bytes short (the flag tests / early returns are not retail's shape yet; the structure of the
// m2c output with its gotos was reconstructed by hand). A missile
// touching `other`: a non-creature (flag 0x20 clear) just stops it (a hidden AutoContainer is opened); a creature hit by
// a player-owned missile of kind 0 is linked into the hit list and the missile spins to its shadow ball's orientation;
// then the target gets a chance to block it (a player: the dodge skill's deflection chance, another creature: its skill
// rank by the world difficulty): a blocked missile leaves a PhProp of its model and is deleted, otherwise the attack
// resolver decides (fCC = 1 for a hit on a player, 2 or 3 otherwise).
void MissileWeapon::msg_collision(GameObject *other)
{
    if (fCC)
        return;
    Creature *owner = 0;
    if (f4C.first)
        owner = (Creature *)f4C.first->object;
    if (!(other->flags & 0x20)) {
        if (typeid(*other) == typeid(AutoContainer))
            other->msg_hurt(0.0f, 0, 0);
        fCC = 2;
        return;
    }
    if (owner && (owner->flags & 0x20) && !owner->isEnemy(other))
        return;
    if ((other->flags & 0x20) && owner && (owner->flags & 0x40)) {
        if (other->flags & 0x40)
            return;
        if (other->flags & 0x1000000)
            return;
        if (fD0 == 0) {
            listOnewayLink(&f124, &other->list00, other);
            fF4 = findClosestShadowBall(other);
            if (fF4 && !(typeid(*other) == typeid(Skeleton))) {
                _modelHeader *model = other->getModel();
                if (model) {
                    Point3 origin;
                    Matrix33 rot;
                    Matrix33 spin;
                    modelGetShadowPos(model, &((Creature *)other)->animation, other->pos, other->heading, fF4, &origin,
                                      0, &rot, ((Creature *)other)->speedScale);
                    matTranspose(&rot, &rot);
                    matIdent(&spin);
                    matRot(&spin, 2, heading);
                    matMul((Matrix33 *)&f100, &spin, &rot);
                }
            } else {
                listDestroy(&f124);
            }
            flags |= 1;
        }
        switch (fD0) {
        case 1:
            fE8 = 0x20;
            fE4 = 10000;
            break;
        case 5:
            fE8 = 0x400;
            fE4 = 10000;
            break;
        case 6:
            fE8 = 0x80;
            fE4 = 10000;
            break;
        }
    }
    Player *player = 0;
    int chance = 0;
    if (other->flags & 0x40) {
        player = (Player *)other;
        chance = (int)(((SkillDodge *)skills[2])->getDeflectionChance(playerGetSkillRank(player->slot, 2)) * 100.0f);
    } else if (((Creature *)other)->fD8) {
        chance = skills[2]->vfn11(0, (int)worldDifficulty);
    }
    if ((unsigned)syncRand() % 100 + 1 < chance) {
        if (other->flags & 0x40)
            player->playerBlockSparks(0);
        if (f1BC && f1C0)
            new (blockAlloc(sizeof(PhProp))) PhProp(pos, (_modelHeader *)f1BC, (_texture *)f1C0, 0x2A, 1, 0, 1.0f);
        objectAddToDeleteList(this);
        return;
    }
    if (!(other->flags & 0x20)) {
        if (typeid(*other) == typeid(PushPhysicsProp))
            fCC = 2;
        return;
    }
    GameObject *attacker = this;
    if (owner)
        attacker = owner;
    int result = gameAttackResolver(other, attacker, (float)fD4, (float)fD8, fE4, fDC, fE0, fE8,
                                    (item::description *)f128, false);
    if (result == 1 && !(other->flags & 0x40))
        fCC = 3;
    else
        fCC = 2;
}
#endif

void P_DeleteTrail(int id);

MissileWeapon::~MissileWeapon()
{
    if (trail)
        P_DeleteTrail(trail);
}

void AnimatedMissile::draw(_modelHeader *model, _texture *texture, float scale)
{
    Matrix34 mat;
    matMakeTransYawScale(&mat, pos, heading + 0x4000, scale);
    modelDraw(model, texture, 1, pos, &mat, &anim, -1, 0, 0);
}

#ifdef NONMATCHING
// 50/70 aligned, 4 bytes smaller. Retail compares with an inline type_info::operator!= (a __eq__ call, then `xori 1`
// and the branch on that value, the constant loads scheduled between them); the out-of-line operator!= declared in
// creature.h gives a __ne__ call, and an inline one here folds the xori into the branch (bnez). `!(a == b)` with the
// declared operator== gives retail's __eq__ call (used below), but the xori is folded the same way (36/70 identical).
// Hurts whatever it hits for 1-6, unless that is the same kind of object as the one that fired it.
void AnimatedMissile::msg_collision(GameObject *other)
{
    GameObject *owner = 0;
    if (f4C.first)
        owner = (GameObject *)f4C.first->object;
    if (!(typeid(*other) == typeid(*owner))) {
        seed = seed * 0x19660D + 0x3C6EF35F;
        other->msg_hurt((float)((int)((seed >> 16) % 6) + 1), this, 0);
        f54 = 1;
    }
}
#endif

// A prop placed by the level: it takes part in the grid, is 4 units wide and has its matrix built from the heading.
Prop::Prop(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    flags |= 0x1809;
    objectUpdateInGrid(this);
    heading = h;
    f140 |= 1;
    radius = 4.0f;
    matMakeTransYaw(&f110, pos, h + 0x4000);
}

// A prop with its model and texture, placed with a matrix; bit 1 of `props` puts it in the run list, bit 2 makes it
// hold still.
Prop::Prop(Point3 at, _modelHeader *model, _texture *texture, long drawFlags, int props, Matrix34 *mat)
    : GameObject(at, 0, 0)
{
    flags |= 0x5809;
    objectUpdateInGrid(this);
    f140 = props | 1;
    radius = 4.0f;
    f110 = *mat;
    f4C = model;
    f50 = texture;
    fE8 = drawFlags;
    if (f140 & 2) {
        objectAddToRunList(this);
        flags |= 0x4000;
    }
    if (f140 & 4)
        flags |= 0x1000;
}

// The same, with the model and texture looked up by name in a lump.
Prop::Prop(Point3 at, char *lump, char *modelName, char *textureName, long drawFlags, int props, Matrix34 *mat)
    : GameObject(at, 0, 0)
{
    flags |= 0x1809;
    objectUpdateInGrid(this);
    f140 = props | 1;
    radius = 4.0f;
    f110 = *mat;
    strcpy(f54, lump);
    strcpy(f64, modelName);
    strcpy(fA4, textureName);
    f4C = (_modelHeader *)lumpFindResource(f54, f64);
    f50 = (_texture *)lumpFindResource(f54, fA4);
    fE8 = drawFlags;
    if (f140 & 2) {
        objectAddToRunList(this);
        flags |= 0x4000;
    }
    if (f140 & 4)
        flags |= 0x1000;
}

// The model and texture come from a lump by name; it starts at a random heading, and its centre is taken from the
// model's bounding box (bit 2 of `props` moves the prop so that its centre sits at the given point).
Prop::Prop(Point3 at, char *lump, char *modelName, char *textureName, long drawFlags, int props) : GameObject(at, 0, 0)
{
    strcpy(f54, lump);
    strcpy(f64, modelName);
    strcpy(fA4, textureName);
    f4C = (_modelHeader *)lumpFindResource(f54, f64);
    f50 = (_texture *)lumpFindResource(f54, fA4);
    fE8 = drawFlags;
    seed = seed * 0x19660D + 0x3C6EF35F;
    float zero = 0.0f;
    fFC.y = zero;
    fFC.x = zero;
    f30 = zero;
    f10C = 0;
    heading = seed >> 16;
    int minX, minY, minZ, maxX, maxY, maxZ;
    modelGetBoundingBox((_modelHeader *)f4C, drawFlags, &minX, &minY, &minZ, &maxX, &maxY, &maxZ);
    float cx = (minX + maxX) >> 1;
    float cy = (minY + maxY) >> 1;
    float cz = (minZ + maxZ) >> 1;
    fF0.z = cz;
    fF0.x = cx;
    fF0.y = cy;
    f108 = cz - (float)minZ;
    if (props & 4) {
        pos.x += cx;
        pos.y += cy;
        pos.z += cz;
        objectUpdateInGrid(this);
    }
    init(props);
}

#ifdef NONMATCHING
// 89/101 aligned, same size: register numbering only (retail keeps the long in s0 and the texture in s1, and the seed
// temporary in a3 where ours picks a2), plus the order of the vtable and f30 stores and of the f4C/fE8 stores.
// The same with the model and texture given.
Prop::Prop(Point3 at, _modelHeader *model, _texture *texture, long drawFlags, int props) : GameObject(at, 0, 0)
{
    seed = seed * 0x19660D + 0x3C6EF35F;
    float zero = 0.0f;
    fFC.y = zero;
    fFC.x = zero;
    f30 = zero;
    heading = seed >> 16;
    fE8 = drawFlags;
    f50 = texture;
    f4C = model;
    f10C = 0;
    int minX, minY, minZ, maxX, maxY, maxZ;
    modelGetBoundingBox(model, drawFlags, &minX, &minY, &minZ, &maxX, &maxY, &maxZ);
    float cx = (minX + maxX) >> 1;
    float cy = (minY + maxY) >> 1;
    float cz = (minZ + maxZ) >> 1;
    fF0.z = cz;
    fF0.x = cx;
    fF0.y = cy;
    f108 = cz - (float)minZ;
    if (props & 4) {
        pos.x += cx;
        pos.y += cy;
        pos.z += cz;
        objectUpdateInGrid(this);
    }
    init(props);
}
#endif

#ifdef NONMATCHING
// Matches (42/43 -> 43/43 with the two stores in this order) only when Prop::Prop(Point3, int) is an inline function:
// retail's ParticleProp constructor has its body inlined (GameObject ctor, Prop vtable, init, own vtable). Retail also
// has an out-of-line copy of that constructor (0x1547B8), which an inline function only gets when a caller is too
// big to inline it (createByName, deferred), so this stays here until createByName is decompiled.
ParticleProp::ParticleProp(Point3 at, int c) : Prop(at, c)
{
    flags |= 0x4002;
    radius = 12.0f;
}
#endif

extern ParticleDef trailParticleFire2;
extern ParticleDef trailParticleSmoke;
extern const float D_0047FD58;      // upward bias of the sparks' speed

// A random point inside the unit sphere, by rejection, from the object's own generator.
#define OBJ_RAND_IN_SPHERE(v) \
    do { \
        (v).x = OBJ_RAND01() * 2.0f - 1.0f; \
        (v).y = OBJ_RAND01() * 2.0f - 1.0f; \
        (v).z = OBJ_RAND01() * 2.0f - 1.0f; \
    } while ((v).x * (v).x + (v).y * (v).y + (v).z * (v).z > 1.0f)

extern ParticleDef morpheffectParticle1;
extern ParticleDef morpheffectParticle2;
extern float D_0047FE54, D_0047FE58, D_0047FE5C, D_0047FE60, D_0047FE64, D_0047FE68, D_0047FE6C;
void objectRemoveFromGrid(GameObject *o);

#ifdef NONMATCHING
// Draft, 189/488 aligned, 0xAC bytes short (retail keeps the LCG constants in stack slots and the model lookups are not
// shared as here). The change of one creature into another over f4C - f50 frames: first the `from` creature
// glows up while sparks (morpheffectParticle1) fly from random shadow points of one model to those of the other, then
// in a window of frames both flash and throw 20 bursts, then `to` fades in (and `from` leaves the grid); after f4C it
// deletes itself.
void ParticleMorphEffect::msg_run()
{
    if (frameNm >= f4C) {
        delete this;
        return;
    }
    int t = frameNm - f50;
    if ((float)t < D_0047FE54) {
        float s = (float)t * D_0047FE58;
        if (s > 1.0f)
            s = 1.0f;
        float c = s * 220.0f;
        Creature *a = f54;
        a->glow.b2 = 0;
        a->glow.b = 0;
        a->glow.r = (short)s;
        a->glow.g = (short)c;
        a->glow.r2 = (short)s;
        a->glow.g2 = (short)c;
        a->glow.a = (short)c;
        a->glow.pad = (short)c;
        float spread = D_0047FE5C;
        int nFrom = modelGetNmShadowPoints(f54->getModel());
        int nTo = modelGetNmShadowPoints(f58->getModel());
        for (int i = 19; i >= 0; i--) {
            Point3 p, q;
            seed = seed * 0x19660D + 0x3C6EF35F;
            modelGetShadowPos(f54->getModel(), &f54->animation, f54->pos, f54->heading, (seed >> 16) % nFrom, &p, 0, 0,
                              f54->speedScale);
            seed = seed * 0x19660D + 0x3C6EF35F;
            modelGetShadowPos(f58->getModel(), &f58->animation, f58->pos, f58->heading, (seed >> 16) % nTo, &q, 0, 0,
                              f58->speedScale);
            Point3 d;
            d.x = q.x - p.x;
            d.y = q.y - p.y;
            d.z = q.z - p.z;
            Point3 vel = d;
            vel.x *= spread;
            vel.y *= spread;
            vel.z *= spread;
            P_AddParticle(&morpheffectParticle1, &p, &vel, 0.0f);
        }
        t = frameNm - f50;
        if ((float)t < D_0047FE60 && D_0047FE64 < (float)t) {
            objectUpdateInGrid(f58);
            f58->processing &= ~8;
            int n1 = modelGetNmShadowPoints(f54->getModel());
            int n2 = modelGetNmShadowPoints(f58->getModel());
            for (int i = 0; i < 20; i++) {
                Point3 p, q;
                seed = seed * 0x19660D + 0x3C6EF35F;
                modelGetShadowPos(f54->getModel(), &f54->animation, f54->pos, f54->heading, (seed >> 16) % n1, &p, 0, 0,
                                  f54->speedScale);
                seed = seed * 0x19660D + 0x3C6EF35F;
                modelGetShadowPos(f58->getModel(), &f58->animation, f58->pos, f58->heading, (seed >> 16) % n2, &q, 0, 0,
                                  f58->speedScale);
                Point3 r;
                OBJ_RAND_IN_SPHERE(r);
                Point3 vel;
                vel.x = r.x * 16.0f;
                vel.y = r.y * 16.0f;
                vel.z = r.z * 16.0f;
                P_AddParticle(&morpheffectParticle2, &p, &vel, 0.0f);
                P_AddParticle(&morpheffectParticle2, &q, &vel, 0.0f);
            }
            Creature *to = f58;
            Creature *from = f54;
            from->glow.g2 = 0x14;
            from->glow.g = 0x14;
            from->glow.r2 = 0xDC;
            from->glow.a = 0xFA;
            from->glow.r = 0xDC;
            from->glow.b2 = 0;
            from->glow.b = 0;
            from->glow.pad = 0xFA;
            to->glow.g = 0x14;
            to->glow.g2 = 0x14;
            to->glow.a = 0xFA;
            to->glow.r = 0xDC;
            to->glow.r2 = 0xDC;
            to->glow.b2 = 0;
            to->glow.b = 0;
            to->glow.pad = 0xFA;
            t = frameNm - f50;
        }
    }
    if (D_0047FE68 < (float)t) {
        float s = 1.0f - ((float)t - D_0047FE68) * D_0047FE6C;
        if (s < 0.0f)
            s = 0.0f;
        float c = s * 220.0f;
        Creature *to = f58;
        to->glow.b2 = 0;
        to->glow.b = 0;
        to->glow.r = (short)s;
        to->glow.g = (short)c;
        to->glow.g2 = (short)c;
        to->glow.a = (short)c;
        to->glow.r2 = (short)s;
        to->glow.pad = (short)c;
        objectRemoveFromGrid(f54);
        f54->processing |= 8;
    }
}
#endif

#ifdef NONMATCHING
// Draft, 113/208 aligned, 0x38 bytes short: the logic (two draws in the unit sphere, the loop of one pass that GCC
// counts down with bgezl) is retail's, but retail also hoists the high halves of both particle defs into s8/fp, copies
// &p into s6 and reads p.x through it; none of that comes out of plain code here.
// Each frame it throws a fire spark from a random spot around it, with a smoke puff four steps further along its
// velocity, then runs as a prop; it is removed once its timer (f10E) is almost out.
void ParticleProp::msg_run()
{
    Point3 vel;
    Point3 p;
    for (int i = 0; i < 1; i++) {
        OBJ_RAND_IN_SPHERE(vel);
        vel.x *= 2.0f;
        vel.y *= 2.0f;
        vel.z = vel.z * 2.0f + 4.8f;
        OBJ_RAND_IN_SPHERE(p);
        p.x *= 2.0f;
        p.y *= 2.0f;
        p.z *= 2.0f;
        if (p.z < 0.0f)
            p.z = -p.z;
        p.x += pos.x;
        p.y += pos.y;
        p.z += pos.z;
        P_AddParticle(&trailParticleFire2, &p, &vel, 0.0f);
        p.x += vel.x * 4.0f;
        p.y += vel.y * 4.0f;
        p.z += vel.z * 4.0f;
        P_AddParticle(&trailParticleSmoke, &p, &vel, 0.0f);
    }
    Prop::msg_run();
    if (f10E < 10)
        delete this;
}
#endif

#ifdef NONMATCHING
// Draft, 133/192 aligned.
// Everything up to animSetToEnd is retail's; after it retail keeps the 0x3C6EF35F of the generator in s3 across the
// animation calls (we load it into t6 after them), which shifts the loop.
// A pile of gold placed by the level. The amount is a random 10..14 times the "gold" tag's scale (1.0 without the tag) times the treasure ramp, at least 8; then five coin positions are
// scattered in a sphere of radius 8 around it (f84).
extern char D_00483C08[];       // "gold"
Gold::Gold(Point3 at, char **tags) : GameObject(at, 0, tags)
{
    flags |= 0x2208;
    float scale = 1.0f;
    if (findTagString(D_00483C08, 0))
        scale = findTagFloat(D_00483C08, 0);
    float ramp = gameTreasureRamp();
    amount = (int)((float)(int)((unsigned)syncRand() % 5 + 10) * scale * ramp);
    if (!amount)
        amount = 8;
    f4C = 1;
    animInitState(&anim);
    f50 = frameNm;
    animAdd(&anim, (AnimationHeader *)goldAnm.get(), 0x204);
    animSetToEnd(&anim);
    for (int i = 0; i < 5; i++) {
        Point3 r;
        OBJ_RAND_IN_SPHERE(r);
        Point3 s = r;
        Point3 off;
        off.x = s.x * 8.0f;
        off.y = s.y * 8.0f;
        off.z = s.z * 8.0f;
        Point3 p;
        p.x = pos.x + off.x;
        p.z = pos.z + off.z;
        p.y = pos.y + off.y;
        Point3 up;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 8.0f;
        Point3 q;
        q.x = p.x + up.x;
        q.y = p.y;
        q.z = p.z + 8.0f;
        f84[i] = q;
    }
}
#endif

#ifdef NONMATCHING
extern ResourceMap goldModel;
extern ResourceMap goldTex;
extern const float D_0047FD98;      // 1 / 30

// Draft, 100/290 aligned, 0x88 bytes short: logic as retail, but retail keeps the addresses of the per-sparkle
// temporaries (r, off, p, up) in registers and spills them across the P_FaceSprite call (sq/lq), as in the Gold
// constructor draft; none of that comes out of plain code here.
// The coin pile: its model (one coin more for every gold piece, up to 63) with a halo, and five sparkles
// that each pulse over a 60-frame cycle and jump to a new random spot around the pile at the end of it.
void Gold::msg_draw()
{
    if (!amount)
        return;
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    int coins = amount >= 0x3F ? 0x3E : amount;
    _modelHeader *model = (_modelHeader *)goldModel.get();
    _texture *tex = (_texture *)goldTex.get();
    modelDraw(model, tex, 1, pos, &mat, &anim, (1LL << (coins + 1)) - 1, 0, 0);
    int fade = amount + 4 >= 0x1A ? 0x19 : amount + 4;
    int age = frameNm - f50 - 0x14;
    int alpha = age < fade ? age : fade;
    if (alpha < 0)
        alpha = 0;
    int shown = amount >= 0x32 ? 0x32 : amount;
    P_FaceSprite(pos, 12.0f, (float)(shown * 146 + 0x1AF4), 0xFF, 0xC8, 0x32, alpha, haloTexture2, 0, 2);
    if (amount < 11)
        return;
    for (int i = 0; i < 5; i++) {
        int cycle = (frameNm + i * 12) % 60;
        int phase = cycle - 30;
        if (cycle == 59) {
            Point3 r;
            OBJ_RAND_IN_SPHERE(r);
            Point3 s = r;
            Point3 off;
            off.x = s.x * 8.0f;
            off.y = s.y * 8.0f;
            off.z = s.z * 8.0f;
            Point3 p;
            p.x = pos.x + off.x;
            p.z = pos.z + off.z;
            p.y = pos.y + off.y;
            Point3 up;
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = 8.0f;
            Point3 q;
            q.x = p.x + up.x;
            q.y = p.y;
            q.z = p.z + 8.0f;
            f84[i] = q;
            phase = -30;
        }
        if (phase < 0)
            phase = -phase;
        P_FaceSprite(f84[i], 12.0f, (float)(int)((1.0f - (float)phase * D_0047FD98) * 2000.0f), 0xFF, 0xC8, 0x32,
                     alpha * 2, haloTexture1, (short)((frameNm << 12) + (i << 15)), 2);
    }
}
#endif

// The character-lighting markers: placing one sets the global light the characters are lit with (lightStart) from
// its position; the ambient and the first directional light take half of each coordinate as integers.
charAmbient_Light::charAmbient_Light(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 3;
    lightStart.a = (int)(pos.x * 0.5f);
    lightStart.b = (int)(pos.y * 0.5f);
    lightStart.c = (int)(pos.z * 0.5f);
}

charDirectional_Light::charDirectional_Light(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 3;
    lightStart.d = (int)(pos.x * 0.5f);
    lightStart.e = (int)(pos.y * 0.5f);
    lightStart.f = (int)(pos.z * 0.5f);
}

charDirectional_LightD::charDirectional_LightD(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 3;
    lightStart.g = pos.x;
    lightStart.h = pos.y;
    lightStart.i = pos.z;
}

// Draws the model at the prop's position, turned a quarter (heading + 0x4000); f58/f5C are its model and texture.
void CosmeticProp::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    modelDraw((_modelHeader *)f58, (_texture *)f5C, 1, pos, &mat, 0, -1, 0, 0);
}

void CosmeticPropAnim::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    modelDraw((_modelHeader *)f5C, (_texture *)f60, 1, pos, &mat, &anim, f90, 0, 0);
}

struct HaloEntry {              // the first half of a HaloDef
    char pad00[3];
    unsigned char r;            // 0x03
    float size;                 // 0x04
};

// msg_draw's function-local `static HaloEntry halos` (a single 8-byte halo in small data, only `r` is ever set); a
// local static here is placed 0x4000 off by tools/place_data.py (see the stepChange note in gameobject.cpp).
extern HaloEntry pokeHalo asm("halos.1192");

// Draws the model (f4C, texture f50) with its shadow; for a few frames after being poked it pulses a halo.
void UserParamProp::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    if (frameNm - 3 < f168) {
        pokeHalo.r = (int)(fabsf(isin(frameNm << 9)) * 12.0f + 12.0f);
        modelSetHalo((HaloDef *)&pokeHalo, 1);
    }
    _drawRecord *rec = modelDrawShadow((_modelHeader *)f4C, 1, &mat, &anim, 0);
    modelDraw((_modelHeader *)f4C, (_texture *)f50, 1, pos, &mat, &anim, f160, rec, 0);
    modelResetOptionalParams();
}

void UserParamProp::msg_run()
{
    animAdvanceAnimation(&anim, &pos, 0, 0);
    f15C = objectActiveProcessing(this, f15C, 0x1E0);
}

extern const char D_00483BA0[];     // "action"
extern const char D_00462350[];     // "noCollide"
extern const char D_00483BB0[];     // "rname"
extern const char D_00483BB8[];     // "%s.lmp"
extern const char D_00483BC0[];     // "%s.vif"
extern const char D_00483BC8[];     // "%s.tex"
extern const char D_00483BD0[];     // "lump"
extern const char D_00483BD8[];     // "model"
extern const char D_00483BE0[];     // "texture"
extern const char D_00483BE8[];     // "anim"
extern const char D_00462360[];     // "animMask"
extern const char D_00483BF0[];     // "%d"
void animRandomizeTime(AnimationState *a);
void objectRemoveQuotations(char *s);
// A prop the level designer sets up with tags: model and texture from "name" (or "rname", or "lump" +
// "model"/"texture"), an optional looping animation and the model chunks selected by "animMask".
UserParamProp::UserParamProp(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    heading = h;
    if (findTagString((char *)D_00483BA0, 0))
        flags |= 0x100000;
    if (findTagInt((char *)D_00462350, 0))
        flags |= 1;
    flags |= 8;
    char *name = findTagString((char *)D_00483BA8, 0);
    char model[0x80];
    char texture[0x80];
    char lump[0x80];
    if (!name) {
        name = findTagString((char *)D_00483BB0, 0);
        if (name)
            objectRemoveQuotations(name);
    }
    if (name) {
        sprintf(lump, D_00483BB8, name);
        sprintf(model, D_00483BC0, name);
        sprintf(texture, D_00483BC8, name);
        f4C = (_modelHeader *)lumpFindResource(lump, model);
        f50 = (_texture *)lumpFindResource(lump, texture);
    }
    if (!f4C)
        f4C = (_modelHeader *)lumpFindResource(findTagString((char *)D_00483BD0, 0), findTagString((char *)D_00483BD8, 0));
    if (!f50)
        f50 = (_texture *)lumpFindResource(findTagString((char *)D_00483BD0, 0), findTagString((char *)D_00483BE0, 0));
    animInitState(&anim);
    if (findTagString((char *)D_00483BE8, 0)) {
        void *res = lumpFindResource(findTagString((char *)D_00483BD0, 0), findTagString((char *)D_00483BE8, 0));
        animAdd(&anim, (AnimationHeader *)res, 1);
        animRandomizeTime(&anim);
        objectAddToSlowRunList(this);
    }
    if (findTagString((char *)D_00462360, 0)) {
        int mask;
        sscanf(findTagString((char *)D_00462360, 0), D_00483BF0, &mask);
        f160 = modelGetActiveChunks((_modelHeader *)f4C, mask);
    } else {
        f160 = modelGetActiveChunks((_modelHeader *)f4C, 0);
    }
}

// The poke name is the object's "message" tag, looked up as a text string.
int UserParamProp::msg_getPokeName(unsigned short *buf, int who)
{
    f168 = frameNm;
    if (findTagString(D_00483BF8, 0)) {
        ustrcpy(buf, textGetString(findTagString(D_00483BF8, 0)));
        return 1;
    }
    return 0;
}

void UserParamProp::msg_poke(int who)
{
    objectDoMyActions(this, 1);
    delete this;
}

void CosmeticPropAnim::msg_run()
{
    f8C = objectActiveProcessing(this, f8C, 0x1E0);
    animAdvanceAnimation(&anim, &pos, 0, 0);
}

// A player touching a landed coin pile picks it up.
void Gold::msg_collision(GameObject *other)
{
    if (other->flags & 0x20000)
        return;
    if (!f4C)
        return;
    if (!(other->flags & 0x40))
        return;
    if (!amount)
        return;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462370), this, 1.0f);
    hudGivePlayerGold(((PlayerCreature *)other)->playerIndex, pos, amount);
    amount = 0;
    objectAddToDeleteList(this);
}

extern const char D_00483B80[];     // "PickUp"
extern const char D_00483B88[];     // " "
extern const char D_00483B90[];     // " x %d"
int playerMaybeGetItem(int player, item::description *d);

// "PickUp <item name> x <count>"
int ItemProp::msg_getPokeName(unsigned short *buf, int who)
{
    f104 = frameNm;
    ustrcat(buf, textGetString((char *)D_00483B80));
    ustrcat(buf, (char *)D_00483B88);
    ustrcat(buf, item::getName(&contents, 1));
    if (contents.quantity >= 2) {
        char count[0xD0];
        sprintf(count, D_00483B90, contents.quantity);
        ustrcat(buf, count);
    }
    return 1;
}

extern const char D_00483C10[];     // "from"
extern const char D_00483C18[];     // "default"
extern const char D_00483C20[];     // "gate"
extern char levelName[];
extern signed char gotPlayerStartThisLevel;     // 0 none yet, 1 a "default" start, 2 came from this level, 3 gate or named entrance
extern signed char recallEnter;
extern char startEntranceName[];
extern Point3 playerStartPos[4];
extern short playerStartYaw[4];
extern "C" int strcmp(const char *, const char *);

#ifdef NONMATCHING
// 158/164 aligned, 4 bytes smaller (farm: `placed` declared first, heading before flags, (unsigned) for the modulo -> divu):
// what is left is that retail reads recallEnter with lbu in the "gate" test (v1, loaded in the delay slot of the branch
// on the first strcmp's result) and lb elsewhere; recallEnter as plain char or unsigned does not give that mix.
// The player start of a level: the first one found that fits how the player arrived (the default one, the one tagged
// with the level the player came from, the "gate" one after a recall, or the named entrance) claims the level's start
// and lays out the four players' starting spots around it, each turned by up to 2000 from this one's heading.
Player1::Player1(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    int placed = 0;
    heading = h;
    flags |= 3;
    if (gotPlayerStartThisLevel == 3)
        return;
    char *from = findTagString((char *)D_00483C10, 0);
    char *name = findTagString((char *)D_00483BA8, 0);
    if (gotPlayerStartThisLevel <= 0 || (gotPlayerStartThisLevel < 2 && findTagInt((char *)D_00483C18, 0))) {
        placed = 1;
        gotPlayerStartThisLevel = placed;
    }
    if (from && strcmp(levelName + 0xF2, from) == 0 && !recallEnter) {
        placed = 1;
        gotPlayerStartThisLevel = 2;
    } else if (recallEnter && from && strcmp(from, D_00483C20) == 0) {
        placed = 1;
        gotPlayerStartThisLevel = 3;
    }
    if (name && !recallEnter && strcmp(startEntranceName, name) == 0) {
        placed = 1;
        gotPlayerStartThisLevel = 3;
    }
    if (placed) {
        for (int i = 0; i < 4; i++) {
            playerStartPos[i] = objectFindEmptySpot(pos, 0x24, 0x18, 0);
            playerStartYaw[i] = heading + (unsigned)syncRand() % 4000 - 2000;
        }
    }
}
#endif

extern const char D_004623A0[];     // "equipmnt.lmp"
// An item lying in the world, shown with its proxy mesh from equipmnt.lmp.
ItemProp::ItemProp(Point3 at, item::description *d, int props)
    : Prop(at, (char *)D_004623A0, item::globalItem[item::getProxyMeshId(d)].name0,
           item::globalItem[item::getProxyMeshId(d)].name1, -1, props)
{
    contents = *d;
    flags |= 0x102000;
    flags &= ~0x1800;
    if (contents.flags & 0x8000000000LL)
        flags &= ~0x3000;
    objectUpdateInGrid(this);
    matMakeTransYaw(&f110, pos, heading + 0x4000);
}

#ifdef NONMATCHING
// Retail has the Prop(Point3, char *, ..., Matrix34 *) constructor inlined here (0x31c bytes against our 0x1b0 with the
// call). Declaring that constructor `inline` gives the inlined body, 0x310 bytes, 88/194 aligned (retail keeps one
// register fewer: -1 and the lump pointer are loaded late), but then GCC emits no out-of-line copy of it, which retail
// has at 0x154490, so that cannot be used.
// An item lying in the world with the given orientation: shown with the item's proxy mesh, in the run list when
// bit 1 of the prop's flags says so.
ItemProp::ItemProp(Point3 at, item::description *d, Matrix34 *mat)
    : Prop(at, (char *)D_004623A0, item::globalItem[item::getProxyMeshId(d)].name0,
           item::globalItem[item::getProxyMeshId(d)].name1, -1, 0, mat)
{
    contents = *d;
    flags |= 0x102000;
    flags &= ~0x1800;
    if (contents.flags & 0x8000000000LL)
        flags &= ~0x3000;
    objectUpdateInGrid(this);
}
#endif

#include "body.h"
extern const float D_0047FD9C;      // 10000.0f
void matToQuaternion(Quat *q, Matrix34 *m);
int lilog2(long v);

// Saves the three resource names (string-pool ids), the scale (a power of two as one byte, otherwise -1 and the raw
// 64-bit value), the orientation as a normalized quaternion in bytes and a short, and the position as shorts.
int Prop::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = objectSaveAddToStringPool(f54);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f64);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(fA4);
    buf += 4;
    if ((1LL << lilog2(fE8)) == fE8) {
        *buf++ = lilog2(fE8);
    } else {
        *(int *)buf = -1;
        buf += 4;
        *(long long *)buf = fE8;
        buf += 8;
        *buf++ = 0;
    }
    Quat q;
    matToQuaternion(&q, &f110);
    quatNormalize(&q);
    *buf = (int)(q.x * 127.0f);
    buf += 1;
    *buf = (int)(q.y * 127.0f);
    buf += 1;
    *buf = (int)(q.z * 127.0f);
    buf += 1;
    *(short *)buf = (int)(q.w * D_0047FD9C);
    buf += 2;
    *(short *)buf = (int)f110.m[9];
    buf += 2;
    *(short *)buf = (int)f110.m[10];
    buf += 2;
    *(short *)buf = (int)f110.m[11];
    buf += 2;
    return buf - start;
}

extern const float D_0047FDA0;      // 1 / 127
extern const float D_0047FDA4;      // 1 / 10000
void quatToMat(Matrix34 *m, Quat *q);

// Its float constants are literals, as in the original (declared as extern D_ floats they compiled differently).
int Prop::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    char *lump = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    char *model = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    char *texture = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 1;
    strcpy(f54, lump);
    strcpy(f64, model);
    strcpy(fA4, texture);
    flags |= 0x1000;
    Quat q;
    int shift = buf[-1];
    if (shift == -1) {
        buf += 11;
        fE8 = *(long long *)(buf - 8);
        buf += 1;
    } else {
        fE8 = 1LL << shift;
    }
    buf += 1;
    int bx = buf[-1];
    buf += 1;
    int by = buf[-1];
    buf += 1;
    int bz = buf[-1];
    buf += 2;
    int bw = ((short *)buf)[-1];
    buf += 2;
    q.x = bx * 0.007874016f;
    q.y = by * 0.007874016f;
    q.z = bz * 0.007874016f;
    q.w = bw * 0.0001f;
    quatToMat(&f110, &q);
    float tx = ((short *)buf)[-1];
    buf += 2;
    float ty = ((short *)buf)[-1];
    buf += 2;
    float tz = ((short *)buf)[-1];
    f110.m[9] = tx;
    f110.m[10] = ty;
    f110.m[11] = tz;
    f4C = (_modelHeader *)lumpFindResource(f54, f64);
    f50 = (_texture *)lumpFindResource(f54, fA4);
    return buf - start;
}

// The item is saved packed, followed by the Prop's own data.
int ItemProp::msg_save(char *buf)
{
    char *start = buf;
    item::pack(&contents);
    *(item::description *)buf = contents;
    buf += sizeof(item::description);
    item::unpack(&contents);
    buf += Prop::msg_save(buf);
    return buf - start;
}

int ItemProp::msg_load(char *buf)
{
    char *start = buf;
    flags = (flags | 0x100000) & ~0x800;
    contents = *(item::description *)buf;
    buf += sizeof(item::description);
    item::unpack(&contents);
    buf += Prop::msg_load(buf);
    if (contents.flags & 0x8000000000LL)
        flags &= ~0x3000;
    matMakeTransYaw(&f110, pos, heading + 0x4000);
    return buf - start;
}

extern HaloEntry itemHalo asm("halos.1292");
extern const float D_0047FDA8;      // 1 / 15
extern const float D_0047FDAC;      // 6000

// Draws the item model; while it was just poked, or has a proxy glow, it pulses a halo, and a legendary-looking item
// (flag 0x10000000) shows a flashing sprite for the first 30 frames of every 256.
void ItemProp::msg_draw()
{
    if (!(f140 & 1))
        matMakeTransYaw(&f110, pos, heading + 0x4000);
    if (frameNm - 3 < f104 || (contents.entry->flags2 & 0x8000000000LL)) {
        itemHalo.r = (int)(fabsf(isin(frameNm << 9)) * 12.0f + 12.0f);
        modelSetHalo((HaloDef *)&itemHalo, 1);
    } else {
        item::setupHalo(&contents, 5.0f);
    }
    if (contents.flags & 0x10000000) {
        int t = (unsigned char)frameNm;
        if (t < 30) {
            float s = (15 - __builtin_abs(t - 15)) * D_0047FDA8;
            s = s * s;
            P_FaceSprite(pos, 10.0f, s * D_0047FDAC, 128, 128, 128, (int)(s * 64.0f), haloTexture1,
                         (short)(frameNm << 10), 3);
        }
    }
    modelDraw((_modelHeader *)f4C, (_texture *)f50, 1, pos, &f110, 0, fE8, 0, 0);
    modelResetOptionalParams();
}

extern HaloEntry physHalo asm("halos.1170");
void matScale(Matrix34 *m, float s);
void matTrans(Matrix34 *m, float x, float y, float z);

// The prop's model drawn from its rigid body: the matrix is the transposed rotation plus the body position, scaled and
// moved by the model's pivot (fF0); the halo works as for ItemProp when the prop glows.
void PhProp::msg_draw()
{
    f110.m[0] = body.orient[0];
    f110.m[1] = body.orient[3];
    f110.m[2] = body.orient[6];
    f110.m[3] = body.orient[1];
    f110.m[4] = body.orient[4];
    f110.m[5] = body.orient[7];
    f110.m[6] = body.orient[2];
    f110.m[7] = body.orient[5];
    f110.m[8] = body.orient[8];
    f110.m[9] = body.pos.x;
    f110.m[10] = body.pos.y;
    f110.m[11] = body.pos.z;
    matScale(&f110, scale);
    matTrans(&f110, -fF0.x, -fF0.y, -fF0.z);
    if (glows) {
        if (frameNm - 3 < f104 || (contents.entry->flags2 & 0x8000000000LL)) {
            physHalo.r = (int)(fabsf(isin(frameNm << 9)) * 12.0f + 12.0f);
            modelSetHalo((HaloDef *)&physHalo, 1);
        } else {
            item::setupHalo(&contents, 5.0f);
        }
    }
    modelDraw((_modelHeader *)f4C, (_texture *)f50, 1, body.pos, &f110, 0, fE8, 0, 0);
    if (glows)
        modelResetOptionalParams();
}

_drawRecord *modelDrawShadow(_modelHeader *m, int a, Matrix34 *mat, AnimationState *anim, char b);

// Draws the pushable block's model (f104, texture f108) from its rigid body, which starts at 0x50 (position at 0x60,
// rotation at 0x94): the matrix is the transposed rotation plus the position.
void PushPhysicsProp::msg_draw()
{
    float *b = (float *)this;
    Matrix34 mat;
    mat.m[0] = b[37];
    mat.m[1] = b[40];
    mat.m[2] = b[43];
    mat.m[3] = b[38];
    mat.m[4] = b[41];
    mat.m[5] = b[44];
    mat.m[6] = b[39];
    mat.m[7] = b[42];
    mat.m[8] = b[45];
    mat.m[9] = b[24];
    mat.m[10] = b[25];
    mat.m[11] = b[26];
    _drawRecord *rec = modelDrawShadow((_modelHeader *)f104, 1, &mat, 0, 0);
    modelDraw((_modelHeader *)f104, (_texture *)f108, 1, *(Point3 *)&b[24], &mat, 0, -1, rec, 0);
}

// Saves the push strength (f100), three string-pool ids (f10C..f114, strings despite their type) and the 13 floats of
// the rigid body from 0x60 (position, orientation, velocities).
int PushPhysicsProp::msg_save(char *buf)
{
    char *start = buf;
    float *b = (float *)this;
    *(float *)buf = f100;
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)f10C);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)f110);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)f114);
    buf += 4;
    *(float *)buf = b[24];
    buf += 4;
    *(float *)buf = b[25];
    buf += 4;
    *(float *)buf = b[26];
    buf += 4;
    *(float *)buf = b[27];
    buf += 4;
    *(float *)buf = b[28];
    buf += 4;
    *(float *)buf = b[29];
    buf += 4;
    *(float *)buf = b[30];
    buf += 4;
    *(float *)buf = b[31];
    buf += 4;
    *(float *)buf = b[32];
    buf += 4;
    *(float *)buf = b[33];
    buf += 4;
    *(float *)buf = b[34];
    buf += 4;
    *(float *)buf = b[35];
    buf += 4;
    *(float *)buf = b[36];
    buf += 4;
    return buf - start;
}

extern const float D_0047FDB0;      // 1.2
extern const float D_0047FDB4;      // 1.2 (the constructor's own copy)

// A pushable block of the level: `strength` (f100) sizes it (twice that high, 1.2 times that wide); the model and its
// two animations come from the lump `lump`. The body's centre (at 0x60) is the position lifted by that height.
PushPhysicsProp::PushPhysicsProp(Point3 at, short h, char *lump, char *model, char *tex, float strength)
    : GameObject(at, 0, 0)
{
    _body *body = (_body *)&f50;
    f100 = strength;
    f10C = (GameObject *)lump;
    f110 = (GameObject *)model;
    f114 = (GameObject *)tex;
    f104 = (int)lumpFindResource((char *)f10C, (char *)f110);
    f108 = (int)lumpFindResource((char *)f10C, (char *)f114);
    flags |= 0x10;
    height = f100 + f100;
    radius = f100 * D_0047FDB4;
    f4C = 0;
    bodyInit(body, 1.0f, 1.0f, height, height, height);
    pos.z += f100;
    *(Point3 *)((char *)this + 0x60) = pos;
    pos.z -= f100;
    objectAddToRunList(this);
    fE8 = pos;
    fF4 = 0;
    fF8 = 0;
    fFC = 0;
}

// Reads what msg_save wrote; the block is sized from the push strength (f100): twice that high, 1.2 times that wide.
int PushPhysicsProp::msg_load(char *buf)
{
    char *start = buf;
    float *b = (float *)this;
    buf += 4;
    f100 = ((float *)buf)[-1];
    buf += 4;
    f10C = (GameObject *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f110 = (GameObject *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f114 = (GameObject *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    f104 = (int)lumpFindResource((char *)f10C, (char *)f110);
    f108 = (int)lumpFindResource((char *)f10C, (char *)f114);
    height = f100 + f100;
    radius = f100 * D_0047FDB0;
    bodyInit((_body *)&f50, 1.0f, 1.0f, height, height, height);
    buf += 4;
    b[24] = ((float *)buf)[-1];
    buf += 4;
    b[25] = ((float *)buf)[-1];
    buf += 4;
    b[26] = ((float *)buf)[-1];
    buf += 4;
    b[27] = ((float *)buf)[-1];
    buf += 4;
    b[28] = ((float *)buf)[-1];
    buf += 4;
    b[29] = ((float *)buf)[-1];
    buf += 4;
    b[30] = ((float *)buf)[-1];
    buf += 4;
    b[31] = ((float *)buf)[-1];
    buf += 4;
    b[32] = ((float *)buf)[-1];
    buf += 4;
    b[33] = ((float *)buf)[-1];
    buf += 4;
    b[34] = ((float *)buf)[-1];
    buf += 4;
    b[35] = ((float *)buf)[-1];
    buf += 4;
    b[36] = ((float *)buf)[-1];
    bodyUpdateMatrix((_body *)&f50);
    return buf - start;
}

extern const float D_0047FDB8;      // 0.01
extern const float D_0047FDBC;      // -10000
extern const float D_0047FDC0;      // 10000
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);

#ifdef NONMATCHING
// First draft, 75/120 aligned, 16 bytes shorter than retail (retail keeps `this` in s3 and the list cursor in s2, and
// has the push test and the box fill laid out differently); the control flow follows the asm.
// A player pushing the block (flag 0x40): it is nudged along the player's facing (0x4AC/0x4B0) when it is not already
// moving that way, and every pushable block within its radius gets the push timer (fFC) set to 190 frames. Touching
// another block takes over the larger of the two timers.
void PushPhysicsProp::msg_collision(GameObject *other)
{
    float *b = (float *)this;
    if (other->flags & 0x40) {
        float fx = ((float *)other)[0x4AC / 4];
        float fy = ((float *)other)[0x4B0 / 4];
        float inv = 1.0f / sqrtf(fx * fx + fy * fy);
        Point3 dir;
        dir.x = fx * inv;
        dir.y = fy * inv;
        dir.z = 0;
        if (b[31] * dir.x + b[32] * dir.y < 1.0f) {
            b[31] = b[31] + fx * D_0047FDB8;
            b[32] = b[32] + fy * D_0047FDB8;
        }
        Point3 lo;
        Point3 hi;
        lo.x = pos.x - radius;
        lo.y = pos.y - radius;
        lo.z = D_0047FDBC;
        hi.x = pos.x + radius;
        hi.y = pos.y + radius;
        hi.z = D_0047FDC0;
        GameObject *list[16];
        objectFindInBox(lo, hi, list, 16);
        for (GameObject **p = list; *p;) {
            GameObject *o = *p++;
            if (typeid(*o) == typeid(PushPhysicsProp))
                ((PushPhysicsProp *)o)->fFC = (GameObject *)0xBE;
        }
    }
    if (typeid(*other) == typeid(PushPhysicsProp)) {
        int theirs = (int)((PushPhysicsProp *)other)->fFC;
        int mine = (int)fFC;
        fFC = (GameObject *)(theirs < mine ? mine : theirs);
    }
}
#endif

extern const float D_0047FD5C;      // 1 / 60

// (-0.1f and -0.4f are literals: retail reads them from the constant pool next to D_0047FD5C, which place_data
// puts at the retail addresses.)
// Sets up the rigid body (at 0x190) from the model's bounding box: size, start position, the velocity from the Prop's
// fFC/f100/f30 per frame, a random spin (stronger when `c` has 0x10 or 0x400), the orientation from the matrix, and
// the log2 of the scale word; 0x1000 makes the body immovable.
void PhProp::initStuff(int c)
{
    if (glows) {
        if (contents.flags & 0x20000)
            c |= 0x1000;
    }
    int minX, minY, minZ, maxX, maxY, maxZ;
    modelGetBoundingBox((_modelHeader *)f4C, fE8, &minX, &minY, &minZ, &maxX, &maxY, &maxZ);
    _body *b = (_body *)&body;
    float x0 = minX * scale;
    float x1 = maxX * scale;
    float y0 = minY * scale;
    float y1 = maxY * scale;
    float z0 = minZ * scale;
    float z1 = maxZ * scale;
    bodyInit(b, 1.0f, 1.0f, x1 - x0, y1 - y0, z1 - z0);
    body.pos = pos;
    body.vel.x = fFC.x * D_0047FD5C;
    body.vel.y = fFC.y * D_0047FD5C;
    body.vel.z = f30 * D_0047FD5C;
    float k = 2.0f;
    if (c & 0x10)
        k = 10.0f;
    if (c & 0x400)
        k = 10.0f;
    body.angMom.x = (OBJ_RAND01() * 2.0f - 1.0f) * k;
    body.angMom.y = (OBJ_RAND01() * 2.0f - 1.0f) * k;
    body.angMom.z = (OBJ_RAND01() * 2.0f - 1.0f) * k;
    f22C = -1;
    unsigned long long v = fE8;
    if (v) {
        int n = -1;
        do {
            v >>= 1;
            n++;
        } while (v);
        f22C = n;
    }
    matToQuaternion((Quat *)body.quat, &f110);
    quatNormalize((Quat *)body.quat);
    bodyUpdateMatrix(b);
    if (c & 0x800) {
        f23C = -0.1f;
    } else {
        f23C = -0.4f;
    }
    if (c & 0x1000) {
        body.invInertia[0] = 0;
        body.invInertia[1] = 0;
        body.invInertia[2] = 0;
    }
}

extern const char D_00462260[];
// (the format takes one number: retail passes no fourth argument, the 3 in $a3 is only the divisor's register)
// A physical prop with its model and texture from a lump by name; it carries an item when `d` is given (and then glows).
// A glowing prop plays one of three drop sounds when `c` has 1, 8 or 0x10.
PhProp::PhProp(Point3 at, char *lump, char *model, char *texture, long drawFlags, int c, item::description *d, float sc)
    : Prop(at, lump, model, texture, drawFlags, c)
{
    scale = sc;
    flags |= 0x4000;
    if (d) {
        contents = *d;
        glows = 1;
        flags = (flags | 0x100000) & ~0x800;
    }
    f23A = 0;
    f234 = 0;
    initStuff(c);
    if (glows && (c & 0x19)) {
        char name[0x40];
        seed = seed * 0x19660D + 0x3C6EF35F;
        sprintf(name, D_00462260, (seed >> 16) % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, name), this, 1.0f);
    }
}

// The same with the model and texture given.
PhProp::PhProp(Point3 at, _modelHeader *model, _texture *texture, long drawFlags, int c, item::description *d, float sc)
    : Prop(at, model, texture, drawFlags, c)
{
    scale = sc;
    flags |= 0x4000;
    if (d) {
        contents = *d;
        glows = 1;
        flags = (flags | 0x100000) & ~0x800;
    }
    f23A = 0;
    f234 = 0;
    initStuff(c);
    if (glows && (c & 0x19)) {
        char name[0x40];
        seed = seed * 0x19660D + 0x3C6EF35F;
        sprintf(name, D_00462260, (seed >> 16) % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, name), this, 1.0f);
    }
}

#ifdef NONMATCHING
// 107/200 aligned, 0x338 vs retail 0x344. Structure is retail's (Prop called with c | 4, log2 loop reusing the -1,
// offset rotated through a stack temporary); left: retail keeps the matrix in s0 and `at` in s3 (we swap them),
// reads pos through a pointer register, and orders the loads of the offset differently.
// The same, oriented by a matrix: the offset of the prop from the given point is rotated by it.
PhProp::PhProp(Point3 at, Matrix34 *mat, char *lump, char *model, char *texture, long drawFlags, int c,
               item::description *d, float sc)
    : Prop(at, lump, model, texture, drawFlags, c | 4)
{
    scale = sc;
    f110 = *mat;
    flags |= 0x4000;
    if (d) {
        contents = *d;
        glows = 1;
        flags = (flags | 0x100000) & ~0x800;
    }
    int log2 = -1;
    f22C = log2;
    f23A = 0;
    f234 = 0;
    if (fE8) {
        unsigned long long bits = fE8;
        do {
            bits >>= 1;
            log2++;
        } while (bits);
        f22C = log2;
    }
    Point3 off;
    off.x = pos.x - at.x;
    off.y = pos.y - at.y;
    off.z = pos.z - at.z;
    matTransform(&off, &f110, &off);
    Point3 p;
    p.x = at.x + off.x;
    p.y = at.y + off.y;
    p.z = at.z + off.z;
    pos = p;
    initStuff(c);
    if (glows && (c & 0x19)) {
        char name[0x40];
        seed = seed * 0x19660D + 0x3C6EF35F;
        sprintf(name, D_00462260, (seed >> 16) % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, name), this, 1.0f);
    }
    flags |= 0x2000;
}
#endif

// "PickUp <item name> x <count>"
int PhProp::msg_getPokeName(unsigned short *buf, int who)
{
    f104 = frameNm;
    ustrcat(buf, textGetString((char *)D_00483B80));
    ustrcat(buf, (char *)D_00483B88);
    ustrcat(buf, item::getName(&contents, 1));
    if (contents.quantity >= 2) {
        char count[0xD0];
        sprintf(count, D_00483B90, contents.quantity);
        ustrcat(buf, count);
    }
    return 1;
}

void PhProp::msg_poke(int who)
{
    if (contents.flags & 0x8000000000LL) {
        int taken = 0;
        for (int i = 0; i < nmPlayers; i++) {
            if (playerMaybeGetItem(i, &contents))
                taken = 1;
        }
        if (taken)
            delete this;
    } else if (playerMaybeGetItem(who, &contents)) {
        delete this;
    }
}

// Poking the item hands it to the player (to every player when it is flagged as shared); it vanishes when taken.
void ItemProp::msg_poke(int who)
{
    if (contents.flags & 0x8000000000LL) {
        int taken = 0;
        for (int i = 0; i < nmPlayers; i++) {
            if (playerMaybeGetItem(i, &contents))
                taken = 1;
        }
        if (taken)
            delete this;
    } else if (playerMaybeGetItem(who, &contents)) {
        delete this;
    }
}

extern const float D_0047FE70;      // 65536 / 360
extern const float D_0047FE74;      // 65536 / 360
float distanceToPlane2(Point3 *origin, Point2 *normal, Point3 *p);

#ifdef NONMATCHING
// Draft, 159/220 aligned, 0x30 bytes short: the logic and the frame layout (pos copy, lo, hi, fwd, left, right, found[]
// at 0x00/0x10/0x20/0x30/0x40/0x50/0x60) are retail's, but retail keeps &left, &right and 0.0f in registers (s7, s6,
// $f20: the zero stores go through them) and the found[] base in s8, where we re-form the addresses at each use.
// Adds to `out` the live creatures (flag 0x20) within `radius` of `pos` that lie in front of `heading` (and, unless
// arc is -1, inside the cone of `arc` degrees) and are enemies of `who`, nearest first.
void objectGetSortedCreatureList(Point3 pos, short heading, float radius, float arc, ListHead *out, Creature *who)
{
    Point3 lo;
    Point3 hi;
    Point2 fwd;
    Point2 left;
    Point2 right;
    GameObject *found[512];
    left.x = 0.0f;
    left.y = 0.0f;
    right.x = 0.0f;
    right.y = 0.0f;
    lo.x = pos.x - radius;
    lo.y = pos.y - radius;
    lo.z = pos.z - radius;
    hi.x = pos.x + radius;
    hi.y = pos.y + radius;
    hi.z = pos.z + radius;
    objectFindInBox(lo, hi, found, 512);
    fwd.x = icos(heading);
    fwd.y = isin(heading);
    if (arc != -1.0f) {
        float half = arc * 0.5f * D_0047FE70;
        int turn = (int)(half >= 0.0f ? half + 0.5f : half - 0.5f);
        short a = heading + turn - 0x4000;
        left.x = icos(a);
        left.y = isin(a);
        half = arc * 0.5f * D_0047FE74;
        turn = (int)(half >= 0.0f ? half + 0.5f : half - 0.5f);
        a = heading - turn + 0x4000;
        right.x = icos(a);
        right.y = isin(a);
    }
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (!(o->flags & 0x20))
            continue;
        if (o->flags & 0xD)
            continue;
        if (who && !who->isEnemy(o))
            continue;
        Point3 *p = &o->pos;
        if (arc != -1.0f) {
            if (distanceToPlane2(&pos, &left, p) < 0.0f)
                continue;
            if (distanceToPlane2(&pos, &right, p) < 0.0f)
                continue;
        }
        if (distanceToPlane2(&pos, &fwd, p) > 0.0f) {
            int inserted = 0;
            float dx = pos.x - p->x;
            float dy = pos.y - p->y;
            float d = dx * dx + dy * dy;
            for (ListNode *n = out->first; n; n = n->next) {
                Point3 *q = &((GameObject *)n->object)->pos;
                float qx = pos.x - q->x;
                float qy = pos.y - q->y;
                if (qx * qx + qy * qy <= d) {
                    listInsert(out, n, o);
                    inserted = 1;
                    break;
                }
            }
            if (!inserted)
                listInsert(out, 0, o);
        }
    }
}
#endif
