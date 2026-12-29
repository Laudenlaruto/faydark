// main/Prop (props: physical objects in the world, gold, cosmetic props...)
#include "net.h"
#include "gameobject.h"
#include "animationstate.h"
#include "resource.h"
#include "objectlists.h"
#include "trigger.h"
#include "script.h"      // tolower
#include "autoprop.h"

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

// strticmp is in isolated.cpp: its loop layout depends on the headers (tools/fragile.py: matched by luck).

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
    f60 = (int)lumpFindResource(f4C, f54);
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
    flags |= 0x4081;
    f50 = 0;
    radius = 12.0f;
    if (owner)
        listOnewayLink(&f4C, &owner->list00, owner);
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
    f60 = (int)lumpFindResource(f4C, f54);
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

// MissileWeapon::MissileWeapon: draft in missileweaponctor.cpp (it has Projectile's constructor inlined; 303/330 there).

// AnimatedMissile::AnimatedMissile is in animatedmissilector.cpp (it has Projectile's constructor inlined).

void soundPan2D(int voice, Point3 *at, float pan);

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


#include "vec.h"

// Draft, 159/195 aligned, 8 bytes short (retail keeps 0.001 in $f22 and 0 in $f21 across the whole body; ours has them
// the other way round: rasolve says `zero` must be allocated first, 165/195 that way; retail also adds the clipped
// step with three loads before the stores). A tossed prop flies by its velocity (fFC, f30), slides along walls, bounces on the floor
// and, when its timer (f10E) runs out, is taken off the run list or sinks into the ground and is deleted.
void Prop::msg_run()
{
    if (!(f140 & 1)) {
        float zero = 0.0f;
        float eps = 0.001f;
        Point3 step(fFC.x * 0.016666666f, fFC.y * 0.016666666f, 0.0f);
        if (eps < step.x * step.x + step.y * step.y) {
            Point3 n;
            float t = worldClipMotion(world, pos, step, radius, 1, &n);
            step *= t;
            pos += step;
            objectUpdateInGrid(this);
            if (t < 1.0f) {
                float k = eps - (n.x * fFC.x + n.y * fFC.y);
                if (zero < k) {
                    fFC.x = fFC.x + n.x * k * 1.5f;
                    fFC.y = fFC.y + n.y * k * 1.5f;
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
            if (f30 < -0.1f)
                f30 = -f30 * 0.4f;
            else
                f30 = 0.0f;
        }
        heading += f10C;
        f10C -= 10;
        if (f10C < 0)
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
        item::description *d = f128;
        if (d && *(int *)d) {
            if (fF8) {
                fF8 = 0;
                fxRunWeapon(d, f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 0.0f, 0, 0, 1.0f, &mat);
            } else {
                fxRunWeapon(d, f1BC, (fxWeaponState *)&f12C, pos, heading, 0, 0, 1.0f, 1, 0, 1.0f, &mat);
            }
        }
    }
    modelDraw(f1BC, f1C0, 1, pos, &mat, 0, -1, 0, 0);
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
            Point3 at(pos.x + f1AC.x * 0.08f, pos.y + f1AC.y * 0.08f, pos.z + f1AC.z * 0.08f);
            for (i = 0; i < 10; i++) {
                float t = 0.08f - i * 0.01f;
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

// Hurts whatever it hits for 1-6, unless that is the same kind of object as the one that fired it.
void AnimatedMissile::msg_collision(GameObject *other)
{
    GameObject *owner = 0;
    if (f4C.first)
        owner = (GameObject *)f4C.first->object;
    if (typeid(*other) != typeid(*owner)) {
        seed = seed * 0x19660D + 0x3C6EF35F;
        other->msg_hurt((float)((int)((seed >> 16) % 6) + 1), this, 0);
        f54 = 1;
    }
}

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
    radius = 4.0f;
    f140 = props | 1;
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

// The same with the model and texture given.
Prop::Prop(Point3 at, _modelHeader *model, _texture *texture, long drawFlags, int props) : GameObject(at, 0, 0)
{
    f4C = model;
    fE8 = drawFlags;
    f50 = texture;
    seed = seed * 0x19660D + 0x3C6EF35F;
    heading = seed >> 16;
    f10C = 0;
    f30 = fFC.x = fFC.y = 0.0f;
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

// ParticleProp::ParticleProp is in particlepropctor.cpp (it has Prop's constructor inlined).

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

extern const char D_00462260[];         // "game_swish_chest%d.anm"
int modelGetPrimaryBone(_modelHeader *m, int bits);
void animGetBoneMatrix(AnimationState *anim, int bone, Matrix34 *out);

// The same, oriented by the primary bone of an animated model turned by the heading.
PhProp::PhProp(Point3 at, short h, _modelHeader *model, AnimationState *anim, char *lump, char *name, char *texture,
               long drawFlags, int c, item::description *d, float sc)
    : Prop(at, lump, name, texture, drawFlags, c | 4)
{
    scale = sc;
    flags |= 0x4000;
    if (d) {
        contents = *d;
        glows = 1;
        flags = (flags | 0x100000) & ~0x800;
    }
    f22C = -1;
    f23A = 0;
    f234 = 0;
    for (unsigned long long bits = fE8; bits; bits >>= 1)
        f22C++;
    Matrix34 bone;
    animGetBoneMatrix(anim, modelGetPrimaryBone(model, f22C), &bone);
    Matrix34 turn;
    matMakeTransYawScale(&turn, Point3(0.0f, 0.0f, 0.0f), h + 0x4000, scale);
    matMul(&bone, &bone, &turn);
    Point3 off = pos - at;
    matTransform(&off, &bone, &off);
    pos = at + off;
    initStuff(c);
    if (glows && (c & 0x19)) {
        char sound[0x40];
        seed = seed * 0x19660D + 0x3C6EF35F;
        sprintf(sound, D_00462260, (seed >> 16) % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, sound), this, 1.0f);
    }
    flags |= 0x2000;
}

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

// An item lying in the world with the given orientation: shown with the item's proxy mesh, in the run list when
// bit 1 of the prop's flags says so.
ItemProp::ItemProp(Point3 at, item::description *d, Matrix34 *mat)
    : Prop(at, "equipmnt.lmp", item::globalItem[item::getProxyMeshId(d)].name0,
           item::globalItem[item::getProxyMeshId(d)].name1, -1, 0, mat)
{
    contents = *d;
    flags |= 0x102000;
    flags &= ~0x1800;
    if (contents.flags & 0x8000000000LL)
        flags &= ~0x3000;
    objectUpdateInGrid(this);
}

#include "body.h"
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
    *(short *)buf = (int)(q.w * 1e+4f);
    buf += 2;
    *(short *)buf = (int)f110.m[9];
    buf += 2;
    *(short *)buf = (int)f110.m[10];
    buf += 2;
    *(short *)buf = (int)f110.m[11];
    buf += 2;
    return buf - start;
}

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
            float s = (15 - __builtin_abs(t - 15)) * 0.06666667f;
            s = s * s;
            P_FaceSprite(pos, 10.0f, s * 6e+3f, 128, 128, 128, (int)(s * 64.0f), haloTexture1,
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
    _drawRecord *rec = modelDrawShadow(f104, 1, &mat, 0, 0);
    modelDraw(f104, f108, 1, *(Point3 *)&b[24], &mat, 0, -1, rec, 0);
}

// Saves the push strength (f100), three string-pool ids (f10C..f114, strings despite their type) and the 13 floats of
// the rigid body from 0x60 (position, orientation, velocities).
int PushPhysicsProp::msg_save(char *buf)
{
    char *start = buf;
    float *b = (float *)this;
    *(float *)buf = f100;
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f10C);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f110);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f114);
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


// A pushable block of the level: `strength` (f100) sizes it (twice that high, 1.2 times that wide); the model and its
// two animations come from the lump `lump`. The body's centre (at 0x60) is the position lifted by that height.
PushPhysicsProp::PushPhysicsProp(Point3 at, short h, char *lump, char *model, char *tex, float strength)
    : GameObject(at, 0, 0)
{
    _body *body = (_body *)&f50;
    f100 = strength;
    f10C = lump;
    f110 = model;
    f114 = tex;
    f104 = (_modelHeader *)lumpFindResource(f10C, f110);
    f108 = (_texture *)lumpFindResource(f10C, f114);
    flags |= 0x10;
    height = f100 + f100;
    radius = f100 * 1.2f;
    f4C = 0;
    bodyInit(body, 1.0f, 1.0f, height, height, height);
    pos.z += f100;
    body->pos = pos;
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
    f10C = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f110 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    buf += 4;
    f114 = (char *)objectSaveGetFromStringPool(((int *)buf)[-1]);
    f104 = (_modelHeader *)lumpFindResource(f10C, f110);
    f108 = (_texture *)lumpFindResource(f10C, f114);
    height = f100 + f100;
    radius = f100 * 1.2f;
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
    body.vel.x = fFC.x * 0.016666666f;
    body.vel.y = fFC.y * 0.016666666f;
    body.vel.z = f30 * 0.016666666f;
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
    f22C = -1;
    f23A = 0;
    f234 = 0;
    for (unsigned long long bits = fE8; bits; bits >>= 1)
        f22C++;
    Point3 off = pos - at;
    matTransform(&off, &f110, &off);
    pos = at + off;
    initStuff(c);
    if (glows && (c & 0x19)) {
        char name[0x40];
        seed = seed * 0x19660D + 0x3C6EF35F;
        sprintf(name, D_00462260, (seed >> 16) % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, name), this, 1.0f);
    }
    flags |= 0x2000;
}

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
