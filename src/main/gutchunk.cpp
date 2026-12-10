// Unit main/GutChunk.
#include "creature.h"
#include "gameobject.h"

#include "particle.h"
#include "model.h"
#include "math3d.h"
#include "fx.h"

void fxUpdateDust(int, int, int, int, int, int, int, int);

// Sets the colours and fading of the dust particle that the fire and ice effects throw (8 colour values).
void fxUpdateDust(int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1)
{
    P_UpdateParticleType(&fxDust, r0, g0, b0, a0, r1, g1, b1, a1, 20.6f, 9.5f, -5.0f, 2, 0, 2, 0);
}

void fxClear()
{
    fxUpdateDust(92, 90, 64, 34, 92, 85, 64, 0);
}

FxCreatureState::~FxCreatureState()
{
}

// Counts the frames of its flicker and the life time that is left; the object deletes itself when that runs out.
void FireEffect::msg_run()
{
    if (++f56 >= 60)
        f56 = 0;
    if (f50) {
        if (--f50 == 0)
            delete this;
    }
}

extern int g_BloodLevel;

// A gut chunk is only drawn with the blood setting on (or in a single player game), and not while its flag 1 is set.
void GutChunk::msg_draw()
{
    if ((g_BloodLevel || !netNetworkMode) && !(f248 & 1))
        PhProp::msg_draw();
}

// Fades the text out over its last frames and removes it when they are used up.
void FlyingText::msg_run()
{
    if (f96 < 31)
        f94 -= 3;
    if (f94 < 0)
        f94 = 0;
    if (--f96 <= 0)
        delete this;
}

// The shaft's life time counts down; at 0 it removes itself.
void GlowingShaft::msg_run()
{
    if (--f4C <= 0)
        delete this;
}

// A loose flame burns until the frame stored when it was lit.
void LooseFire::msg_run()
{
    if (f50 < frameNm)
        delete this;
}

extern const char D_00485098[];         // "fx.lmp"
extern const char D_0046D020[];         // "icechunk.vif"
extern const char D_0046D030[];         // "icechunk.tex"
extern const char D_0046D040[];         // "iceshard.vif"
extern const char D_0046D050[];         // "iceshard.tex"
void objectAddToRunList(GameObject *o);

// A flame: deletable, drawn and run every frame, with its life time of 100 frames.
Fire::Fire(Point3 pos) : GameObject(pos, 0, 0)
{
    c28 = -16;
    flags |= 0x4001;
    objectAddToRunList(this);
    f4C = 100;
}

extern const char D_004850F0[];         // "%d,%d"

extern float D_00480B14;                // the recall effect's starting size

// The effect of a recall: a glowing cylinder where the player stands, and the effect's own timers (the order of the four
// stores is the permuter's: f50, f58, the float, f54).
RecallEffect::RecallEffect(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 0x4009;
    new (blockAlloc(sizeof(GlowingCylinder))) GlowingCylinder(pos, 70, 86, 126, 250);
    f50 = 0;
    f58 = 0;
    f5C = D_00480B14;
    f54 = 1;
}

void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);

extern const char D_0046D070[];         // "iceSheetBroken"
char scriptGetGameState(char *name);

// Matched by the permuter farm (1 changed lines from the draft).
GlowingCylinder::GlowingCylinder(Point3 pos, int a, int b, int c, int d) : GameObject(pos, 0, 0) {
    f4C = a;
    flags |= 0x4009;
    f50 = b;
    f52 = c;
    f54 = d;
    flags |= 0x4009;
    objectAddToRunList(this);
    c28 = 0x30;
    f58 = P_StartTrail(1, 0xF4, 0.4f, 4, 0x56, 0x7E, 0xFA, 0xC8);
    P_ExtendTrail(f58, this->pos);
    f5C = P_StartTrail(1, 0xF4, 0.4f, 4, 0x56, 0x7E, 0xFA, 0xC8);
    P_ExtendTrail(f5C, this->pos);
}

extern "C" char *strcpy(char *dst, const char *src);
void ustrcpy(unsigned short *dst, unsigned short *src);

// A floating text, given as an ASCII string or as wide characters, with a random drift; it shows for 3 seconds (30 frames of
// fading, or 180 when f8C is 1).
FlyingText::FlyingText(Point3 pos, char *str, int a, int b, int c, int d, unsigned short *wstr) : GameObject(pos, 0, 0)
{
    flags |= 0x4009;
    f90 = 0;
    if (str)
        strcpy((char *)text, str);
    else
        f90 = 1;
    if (wstr)
        ustrcpy(wtext, wstr);
    f84 = a;
    f88 = b;
    f80 = c;
    f8C = d;
    f78 = eRand() % 60 - 30;
    f7C = eRand() % 60 - 30;
    c28 = -16;
    objectAddToRunList(this);
    if (f8C == 1)
        f96 = 180;
    else
        f96 = 30;
    f94 = 128;
}

extern ParticleDef shimmerElementalParticle;
int gameCloseToCamera(Point3 *p);

#ifdef NONMATCHING
// Draft, 50/106 aligned, 0x1a8 vs 0x190 bytes: the logic is right (calls, constants and the loop are the same) but retail numbers
// the saved registers differently (model s3, anim s6, heading s2) and keeps the icos product in $f20 across the isin call,
// while ours spills more; `vel` as 0.0f or 0 and `drift != 0` made no difference.
// The shimmer of an elemental creature: a particle at every sixth point of the shadow of its model (counting down), pushed
// sideways by `drift` along its heading when that is not 0. Only when the creature is close to the camera.
void fxRunCreatureShimmer(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state,
                          float scale, float drift)
{
    if (!gameCloseToCamera(&at))
        return;
    if (!model)
        return;
    int i = modelGetNmShadowPoints(model) - 1;
    if (i == 0)
        return;
    for (; i >= 0; i -= 6) {
        Point3 p;
        float f;
        Point3 vel;
        Point3 push;
        modelGetShadowPos(model, anim, at, heading, i, &p, &f, 0, scale);
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        if (drift != 0.0f) {
            push.x = icos(heading) * drift;
            push.y = isin(heading) * drift;
            push.z = 0;
            p.x += push.x;
            p.y += push.y;
            p.z += push.z;
        }
        P_AddParticle(&shimmerElementalParticle, &p, &vel, 0.0f);
    }
}
#endif

// Turns a creature into dust: a dust effect at each of the points of its model's shadow.
void fxCreatureToDust(_modelHeader *model, AnimationState *anim, Point3 at, short heading, float scale, float unused)
{
    int count = modelGetNmShadowPoints(model);
    for (int i = 0; i < count; i++) {
        Point3 p;
        float f;
        modelGetShadowPos(model, anim, at, heading, i, &p, &f, 0, scale);
        addEffect(2, p);
    }
}

void modelGetAttachmentMatrix(_modelHeader *m, AnimationState *anim, int n, Matrix34 *out, float scale);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void modelGetShadowPos(_modelHeader *m, Matrix34 *mat, int index, Point3 *out, float *outF);

// Turns a weapon into sparkles: an effect at each point of the weapon's shadow, in the space of its attachment point on the
// holder.
void fxWeaponToSparkles(_modelHeader *holder, _modelHeader *weapon, AnimationState *anim, Point3 at, short heading, float scale,
                        float unused, int attach)
{
    Matrix34 mat;
    Matrix34 turn;
    modelGetAttachmentMatrix(holder, anim, weapon->weaponAttach + attach, &mat, scale);
    matMakeTransYaw(&turn, at, heading + 0x4000);
    matMul(&mat, &mat, &turn);
    int count = modelGetNmShadowPoints(weapon);
    for (int i = 0; i < count; i++) {
        Point3 p;
        float f;
        modelGetShadowPos(weapon, &mat, i, &p, &f);
        addEffect(14, p);
    }
}

extern const char D_0046CFB0[];         // "cylinder.vif"
extern const char D_0046CFC0[];         // "cylinder.tex"
extern float D_004807DC;                // 1 / 10: the fade-in of the cylinder's ambient light
extern float D_004807E0;
extern float D_004807E4;                // the size of the first and second cylinder
extern float D_004807E8;                // the size of the third
_drawRecord *modelDrawEffect(_modelHeader *m, _texture *t, int a, Matrix34 *mat, float f, AnimationState *st, unsigned long flags);
void matMakeTrans(Matrix34 *m, Point3 at);
void matRot(Matrix34 *m, int axis, short angle);
void matScale(Matrix34 *m, float x, float y, float z);

// Three copies of the cylinder model, the first two turning one way and back and the third faster, with an ambient light
// of the cylinder's colour that fades in over its first frames and out over its last ones.
void GlowingCylinder::msg_draw()
{
    short color[4];
    float fade = 1.0f;
    int n = f4C;
    if (n >= 61) {
        fade = (70.0f - n) * D_004807DC;
        color[0] = (int)(f50 * fade);
        color[1] = (int)(f52 * fade);
        color[2] = (int)(f54 * fade);
    } else if (n < 10) {
        fade = n * D_004807E0;
        color[0] = (int)(f50 * fade);
        color[1] = (int)(f52 * fade);
        color[2] = (int)(f54 * fade);
    } else {
        color[0] = f50;
        color[1] = f52;
        color[2] = f54;
    }
    color[3] = 0;
    lightSetAmbientColor(color);
    Matrix34 mat;
    matMakeTrans(&mat, pos);
    matRot(&mat, 2, frameNm * 128);
    matScale(&mat, D_004807E4, D_004807E4, fade + 1.0f);
    _modelHeader *model = (_modelHeader *)lumpFindResource((char *)D_00485098, (char *)D_0046CFB0);
    _texture *tex = (_texture *)lumpFindResource((char *)D_00485098, (char *)D_0046CFC0);
    modelDrawEffect(model, tex, 3, &mat, 2000.0f, 0, -1);
    matMakeTrans(&mat, pos);
    matRot(&mat, 2, -frameNm * 145);
    matScale(&mat, 1.0f, 1.0f, fade + 1.0f);
    modelDrawEffect(model, tex, 3, &mat, 2000.0f, 0, -1);
    matMakeTrans(&mat, pos);
    matRot(&mat, 2, frameNm * 630 / 4);
    matScale(&mat, D_004807E8, D_004807E8, fade + 1.0f);
    modelDrawEffect(model, tex, 3, &mat, 2000.0f, 0, -1);
    lightResetOptionalParams();
}

extern void lightSetAmbientColor(short *color);
extern float D_00480938;                // 1 / 30 twice (the fade-in and the fade-out are separate constants)
extern float D_0048093C;
extern float D_00480940;                // 2.965: the depth of the shaft's cylinders below the fade
extern float D_00480944;                // 1.137 and 1.083: the first cylinder's width
extern float D_00480948;
extern float D_0048094C;                // 371.638: how high the shaft stands
extern float D_00480950;                // 0.2 and 0.4: how much wider the second and third cylinders are
extern float D_00480954;

// A shaft of light: its colour (f54, f56, f58) fades in over the first 30 frames of its life and out over the last 30; the
// ambient light takes the faded colour and the model of the cylinder is drawn three times around the shaft, the first
// one scaled by the fade, the second turning the other way and the third faster.
void GlowingShaft::msg_draw()
{
    short color[4];
    float fade = 1.0f;
    float width;
    int n = f4C;
    if (n > f50 - 30) {
        fade = ((float)f50 - n) * D_00480938;
        color[0] = (int)(f54 * fade);
        color[1] = (int)(f56 * fade);
        color[2] = (int)(f58 * fade);
    } else if (n < 30) {
        fade = n * D_0048093C;
        color[0] = (int)(f54 * fade);
        color[1] = (int)(f56 * fade);
        color[2] = (int)(f58 * fade);
    } else {
        color[0] = f54;
        color[1] = f56;
        color[2] = f58;
    }
    color[3] = 0;
    lightSetAmbientColor(color);
    _modelHeader *model = (_modelHeader *)lumpFindResource((char *)D_00485098, (char *)D_0046CFB0);
    _texture *tex = (_texture *)lumpFindResource((char *)D_00485098, (char *)D_0046CFC0);
    Matrix34 mat;
    width = D_00480944;
    float depth = -(fade + D_00480940);
    Point3 scale(width, D_00480948, depth);
    Point3 at = pos + Point3(0, 0, depth + D_0048094C);
    matMakeTrans(&mat, at);
    matRot(&mat, 2, frameNm * 128);
    matScale(&mat, scale.x, scale.y, scale.z);
    modelDrawEffect(model, tex, 3, &mat, 2000.0f, 0, -1);
    matMakeTrans(&mat, at);
    matRot(&mat, 2, -frameNm * 145);
    matScale(&mat, scale.x + D_00480950, scale.y + D_00480950, scale.z + D_00480950);
    modelDrawEffect(model, tex, 3, &mat, 2000.0f, 0, -1);
    matMakeTrans(&mat, at);
    matRot(&mat, 2, frameNm * 630 / 4);
    matScale(&mat, scale.x + D_00480954, scale.y + D_00480954, scale.z + D_00480954);
    modelDrawEffect(model, tex, 3, &mat, 2000.0f, 0, -1);
    lightResetOptionalParams();
}

struct Font;
extern Font *defaultFont;
extern Matrix44 worldViewMatrix;
extern int damageDisplayOn;
void fontStart(Font *font, int a, unsigned int color, int b);
void fontEnd(void);
void fontPrintCentered(int x, int y, char *text, int color);
void fontPrintCenteredu(int x, int y, unsigned short *text, int color);
float matTransform(Point3 *out, Matrix44 *m, Point3 *in);

// The number (or text) that floats up from a hit, projected to the screen: not at all with the damage display off; f8C 1 is the
// text of a heal-like effect (reddish, lifted and bouncing), f88 1 hides it, f84 picks the colour of the text otherwise.
void FlyingText::msg_draw()
{
    if (!damageDisplayOn)
        return;
    Point3 at;
    Point3 screen;
    Point3 *p;
    at.x = pos.x;
    at.y = pos.y;
    at.z = pos.z + 72.0f;
    if (f8C == 1) {
        fontStart(defaultFont, 5, (f94 << 24) | 0x602060, -1);
        f78 = 5;
        at.z += 60.0f;
    } else {
        if (f88 == 1)
            return;
        if (f84)
            fontStart(defaultFont, 5, (f94 << 24) | 0x8080, -1);
        else
            fontStart(defaultFont, 5, (f94 << 24) | 0x323C3C, -1);
    }
    p = &screen;
    float w = matTransform(p,&worldViewMatrix, &at);
    float scale = 1.0f / w;
    p->x *= scale;
    screen.y *= scale;
    screen.z *= scale;
    if (f90)
        fontPrintCenteredu(f78 + (int)(screen.x * 0.5f) + 0x140, f7C + (int)screen.y + 0xE0, wtext, 1000000);
    else
        fontPrintCentered(f78 + (int)(screen.x * 0.5f) + 0x140, f7C + (int)screen.y + 0xE0, (char *)text, 10000);
    fontEnd();
}

extern char *fxResourceMap[28];         // the names of the resources of the effects (the lump first)

// A gut chunk of the effects lump: the texture depends on bit 1 of its kind.
GutChunk::GutChunk(Point3 at, int drawFlags, int kind, float scale)
    : PhProp(at, fxResourceMap[0], fxResourceMap[20], fxResourceMap[kind & 2 ? 24 : 22], drawFlags, 0xA41, 0, 1.0f)
{
    f248 = kind;
    f250 = pos;
    f25C = 2;
    f260 = 0;
}

// A chunk of gore or ice from a model of the given lump: it remembers where it started.
GutChunk::GutChunk(Point3 at, char *lump, char *model, char *texture, long drawFlags, int c, int kind, float scale)
    : PhProp(at, lump, model, texture, drawFlags, c, 0, scale)
{
    f248 = kind;
    f250 = pos;
    f25C = 2;
    f260 = 0;
}

extern "C" float sqrtf(float);

#ifdef NONMATCHING
// Draft, 45/85 aligned, 0x134 vs 0x15c: the logic is right (attachment matrix, turned by the heading, its translation against
// the previous tip, sqrt of the horizontal motion against |dz|, iatan2); retail keeps the current tip, the previous one and the
// difference as three Point3 temporaries in memory (0x70, 0x80, 0x90) that are stored and reloaded, ours folds them into registers.
// Which way the tip of a weapon is moving: the heading of its motion since the last frame (from the position of the weapon's
// attachment point on the holder), or the holder's own heading when it barely moves sideways.
int fxGetWeaponMotion(_modelHeader *weapon, fxWeaponState *state, Point3 at, short heading, _modelHeader *holder,
                      AnimationState *anim, int attach)
{
    Matrix34 mat;
    Matrix34 turn;
    modelGetAttachmentMatrix(holder, anim, weapon->weaponAttach + attach, &mat, 1.0f);
    matMakeTransYaw(&turn, at, heading + 0x4000);
    matMul(&mat, &mat, &turn);
    Point3 now;
    Point3 before;
    Point3 d;
    now.x = mat.m[9];
    now.y = mat.m[10];
    now.z = mat.m[11];
    before.x = state->prevTip.x;
    before.y = state->prevTip.y;
    before.z = state->prevTip.z;
    d.x = now.x - before.x;
    d.y = now.y - before.y;
    d.z = now.z - before.z;
    int up = (int)d.z;
    if (up < 0)
        up = -up;
    if (sqrtf(d.x * d.x + d.y * d.y) < (float)up)
        return heading;
    return iatan2(d.y, d.x);
}
#endif

// The same for a model that is shown with an animation state.
GutChunk::GutChunk(Point3 at, short h, _modelHeader *model, AnimationState *anim, char *lump, char *name, char *texture,
                   long drawFlags, int c, int kind, float scale)
    : PhProp(at, h, model, anim, lump, name, texture, drawFlags, c, 0, scale)
{
    f248 = kind;
    f250 = pos;
    f25C = 2;
    f260 = 0;
}

extern float D_004807EC;                // 1 / 35: the trail colours fade over the last 35 frames
void P_SetTrailColor(int id, int r, int g, int b, int a);

// The two trails of the cylinder circle around its centre (20 units out, turning with the frame number) while it rises; for
// its last 35 frames their colours fade out, and when its count runs out it removes itself.
void GlowingCylinder::msg_run()
{
    Point3 p;
    p.x = pos.x + icos(frameNm << 11) * 20.0f;
    p.y = pos.y + isin(frameNm << 11) * 20.0f;
    p.z = pos.z + (float)((70 - f4C) * 2);
    P_ExtendTrail(f58, p);
    p.x = pos.x - icos(frameNm << 11) * 20.0f;
    p.y = pos.y - isin(frameNm << 11) * 20.0f;
    P_ExtendTrail(f5C, p);
    if (f4C < 35) {
        float t = f4C * D_004807EC;
        int r, g, b, a;
        a = (int)(t * 200.0f);
        r = (int)(t * 86.0f);
        b = (int)(t * 250.0f);
        g = (int)(t * 126.0f);
        P_SetTrailColor(f58, r, g, b, a);
        P_SetTrailColor(f5C, r, g, b, a);
    }
    if (--f4C <= 0)
        delete this;
}

// A block of ice: not created at all once the ice sheet of the level has been broken.
Ice::Ice(Point3 pos, short h, char *lump, char *model, char *texture, char *a, char *b) : GameObject(pos, 0, 0)
{
    c28 = 0x78;
    if (scriptGetGameState((char *)D_0046D070)) {
        delete this;
        return;
    }
    heading = h;
    flags |= 9;
    f54 = texture;
    f58 = a;
    f5C = b;
    f4C = lump;
    f50 = model;
    f60 = (GameObject *)lumpFindResource(lump, model);
    f64 = (int)lumpFindResource(f4C, f54);
    radius = 200.0f;
    height = 200.0f;
    objectAddToRunList(this);
}

// Draws the block of ice with its model and texture, turned a quarter around its heading.
void Ice::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    modelDraw((_modelHeader *)f60, (_texture *)f64, 1, pos, &mat, 0, -1, 0, 0);
}

// An ice chunk that is not drawn until its count has been used up once.
IceChunk::IceChunk(Point3 pos, int heading) : GameObject(pos, 0, 0)
{
    f4C = 1;
    this->heading = heading;
    flags = 9;
    objectAddToRunList(this);
}

// A cloud of dust: it lives from now for `delay` frames, with a puff rate of at least 10.
dustCloud::dustCloud(Point3 pos, int delay, int rate, int a, int b) : GameObject(pos, 0, 0)
{
    f4C = pos;
    f58 = frameNm + delay;
    f64 = a;
    f68 = b;
    f5C = rate;
    if (f5C < 10)
        f5C = 10;
    flags |= 3;
    f60 = 10.0f;
    objectAddToRunList(this);
}

extern ParticleDef hitParticleDust2_007D69C0;
#include "monsters.h"

// Until it ends, the cloud puffs out f5C / 10 dust particles a frame from random points within f60 units (the radius
// grows towards f5C); every second it hurts everything in its box (f68 damage), except Cyclopes when f64 is 0.
#ifdef NONMATCHING // 212/263 aligned: register numbering and the typeid loop's branch-likely shape differ
void dustCloud::msg_run()
{
    if (frameNm < f58) {
        if (f60 < (float)f5C)
            f60 += 0.5f;
        for (int i = 0; i < f5C / 10; i++) {
            Point3 vel;
            Point3 at;
            do {
                at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
            Point3 *pa = &at;
            Point3 *pp = &pos;
            pa->x = pa->x * f60;
            at.y = at.y * f60;
            at.z = at.z * f60;
            pa->x = pa->x + pp->x;
            at.y = at.y + pp->y;
            at.z = at.z + pp->z;
            Point3 *pv = &vel;
            do {
                pv->x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                pv->y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                pv->z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (pv->x * pv->x + pv->y * pv->y + pv->z * pv->z > 1.0f);
            vel.x *= 5.0f;
            vel.y *= 5.0f;
            vel.z *= 5.0f;
            P_AddParticle(&hitParticleDust2_007D69C0, &at, &vel, 0.0f);
        }
        if (frameNm % 60 == 0) {
            GameObject *list[64];
            float r = (float)(int)f60;
            Point3 lo, hi;
            lo.x = pos.x - r;
            lo.y = pos.y - r;
            lo.z = pos.z - r;
            hi.x = pos.x + r;
            hi.y = pos.y + r;
            hi.z = pos.z + r;
            objectFindInBox(lo, hi, list, 64);
            GameObject **p = list;
            if (list[0]) {
                do {
                    GameObject *o = *p++;
                    if (f64 || !(typeid(*o) == typeid(Cyclops)))
                        gameAttackResolver(o, 0, (float)f68, (float)f68, 100000, 0, 0, 0x5000040, 0, false);
                } while (*p);
            }
        }
    } else {
        delete this;
    }
}
#endif

// A shaft of light that lives for `life` frames.
GlowingShaft::GlowingShaft(Point3 pos, int life, int a, int b, int c) : GameObject(pos, 0, 0)
{
    f4C = life;
    f50 = life;
    f54 = a;
    f56 = b;
    f58 = c;
    flags |= 0x4009;
    objectAddToRunList(this);
    c28 = 0x30;
}

extern const char D_004850F8[];         // "%d"
void objectAddToMediumRunList(GameObject *o);

// A water spout: its direction (18.4 units long) follows the heading it is given.
WaterSpout::WaterSpout(Point3 pos, int h) : GameObject(pos, 0, 0)
{
    c28 = -16;
    heading = h;
    f4C.x = icos((short)h) * 18.4;
    f4C.y = isin(heading) * 18.4;
    flags = 9;
    objectAddToRunList(this);
    f58 = 0;
    f59 = 0;
}

#ifdef NONMATCHING
// Draft, 44/51 aligned, 0xc8 vs 0xd8: retail keeps the store of the parsed number to f54 (`lhu v1,16(sp); sh v1,84(s0)`) before the
// one of the heading and the 100, and sign-extends the heading (sll/sra) with a `li a0,1` in between: what that stands for
// is not known (a dead store is dropped here).
// A shooter: the number in its tag is read, then its timer is set to 100 frames.
Shooter::Shooter(Point3 pos, int heading, char **tagList) : GameObject(pos, 0, tagList)
{
    int value = 0;
    if (tags[0])
        sscanf(tags[0], D_004850F8, &value);
    f54 = value;
    f52 = heading;
    f54 = 100;
    for (int i = 3; i >= 0; i--)
        f4D[i] = 0;
    f4C = 0;
    flags |= 9;
    objectAddToMediumRunList(this);
}
#endif

// A trap that shoots missiles: its tag holds the two numbers "a,b" (found with the permuter: `flags |= 9` goes last).
MissileTrap::MissileTrap(Point3 pos, int heading, char **tagList) : GameObject(pos, 0, tagList)
{
    int a = 0;
    int b = 0;
    if (tags[0])
        sscanf(tags[0], D_004850F0, &a, &b);
    this->heading = heading;
    f4C = a;
    f4E = b;
    flags |= 9;
}

// A flame that burns for `seconds` (without a limit when it is 0), with a random flicker phase and speed.
FireEffect::FireEffect(Point3 pos, float seconds) : GameObject(pos, 0, 0)
{
    flags |= 0x420C;
    f50 = 0;
    f4C.first = 0;
    if (seconds > 0)
        f50 = (int)(seconds * 60.0f);
    f56 = eRand() % 60;
    f54 = eRand() % 6000 + 8000;
    objectAddToRunList(this);
}

// A flame that goes out 120 frames from now; when `owner` is given it is linked to it.
LooseFire::LooseFire(Point3 pos, GameObject *owner) : GameObject(pos, 0, 0)
{
    ListHead *links = &f4C;
    links->first = 0;
    if (owner)
        listOnewayLink(links, (ListHead *)owner, owner);
    f50 = frameNm + 120;
    addEffect(5, this->pos);
    objectAddToRunList(this);
    flags |= 0x420C;
    radius = 10.0f;
}

LooseIceChunk::LooseIceChunk(Point3 pos, int drawFlags)
    : PhProp(pos, (char *)D_00485098, (char *)D_0046D020, (char *)D_0046D030, drawFlags, 0x30A, 0, 1.0f)
{
}

FrostStormIceChunk::FrostStormIceChunk(Point3 pos, int drawFlags)
    : PhProp(pos, (char *)D_00485098, (char *)D_0046D040, (char *)D_0046D050, drawFlags, 0x302, 0, 1.0f)
{
}

PhIce::PhIce(Point3 pos, char *lump, char *model, char *texture, long drawFlags, int c)
    : PhProp(pos, lump, model, texture, drawFlags, c, 0, 1.0f)
{
    f24C = 0;
    f248 = 0;
}

extern const char D_0046D010[];         // "equipmnt.lmp"
extern float D_00480910;                // the chunk's size
void matMakeTrans(Matrix34 *m, Point3 at);
void matRot(Matrix34 *m, int axis, short angle);
void matScale(Matrix34 *m, float x, float y, float z);

// A falling ice chunk: counts its frames down and draws itself spinning around the vertical axis.
void IceChunk::msg_run()
{
    Matrix34 mat;
    f4C--;
    matMakeTrans(&mat, pos);
    matRot(&mat, 2, frameNm * 128);
    matScale(&mat, D_00480910, D_00480910, 1.0f);
    _modelHeader *model = (_modelHeader *)lumpFindResource((char *)D_0046D010, (char *)D_0046D020);
    _texture *tex = (_texture *)lumpFindResource((char *)D_0046D010, (char *)D_0046D030);
    modelDraw(model, tex, 5, pos, &mat, 0, -1, 0, 0);
}

// An ice chunk with nothing left of its count is removed the next time it is drawn.
void IceChunk::msg_draw()
{
    if (f4C == 0)
        delete this;
}

void objectUpdateInGrid(GameObject *o);

// An invisible missile that only hurts: it flies on with `vel`; bit 4 of `dmgFlags` makes it collide too.
DummyDamager::DummyDamager(Point3 pos, Point3 vel, int a, int size, int dmgFlags, float f, int c, Creature *owner, short s)
    : Projectile(pos, owner, 0)
{
    f54 = vel;
    f6C = a;
    radius = (float)size;
    flags |= 0x4008;
    f68 = f;
    f64 = c;
    f6E = s;
    f60 = dmgFlags;
    if (dmgFlags & 4)
        flags |= 1;
    objectAddToRunList(this);
}

// A cloud of poison gas: it works `delay` frames from now, `a` is its strength (at least 10), linked to its owner if it has one.
poisonGasSpell::poisonGasSpell(Point3 pos, int delay, int a, int b, GameObject *owner, int c) : GameObject(pos, 0, 0)
{
    ListHead *links = &f4C;
    links->first = 0;
    f50 = pos;
    f5C = frameNm + delay;
    f60 = a;
    f68 = b;
    f6C = c;
    if (owner)
        listOnewayLink(links, (ListHead *)owner, owner);
    if (f60 < 10)
        f60 = 10;
    flags |= 3;
    f64 = 10.0f;
    objectAddToRunList(this);
}

FrostStormIceShard::FrostStormIceShard(Point3 at, Point3 vel, float scale) : GameObject(at, 0, 0)
{
    flags |= 0x421D;
    pos = at;
    f4C = 0;
    expireFrame = frameNm + 120;
    this->vel = vel;
    radius = scale * 12.0f;
    this->scale = scale;
    objectUpdateInGrid(this);
    objectAddToRunList(this);
}

void matIdent(Matrix34 *m);
void matTrans(Matrix34 *a, float x, float y, float z);

// Draws the shard (while its count is 0) with a little ambient light, turned a quarter around and stretched to twice its size
// along the first axis.
void FrostStormIceShard::msg_draw()
{
    Matrix34 mat;
    if (f4C == 0) {
        short ambient[4] = {7, 7, 0x2B, 0x80};
        lightSetAmbientOffset(ambient);
        matIdent(&mat);
        matTrans(&mat, pos.x, pos.y, pos.z);
        matRot(&mat, 1, -0x3FFF);
        float size = scale * 0.5f;
        matScale(&mat, size + size, size, size);
        _modelHeader *model = (_modelHeader *)lumpFindResource((char *)D_00485098, (char *)D_0046D040);
        _texture *tex = (_texture *)lumpFindResource((char *)D_00485098, (char *)D_0046D050);
        modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
        lightResetOptionalParams();
    }
}

extern ParticleDef froststormParticle3;

#ifdef NONMATCHING
// NONMATCHING draft from the asm (same shape as dustCloud::msg_run), 175/362 aligned, size 0x510 vs 0x5a8.
// The shard falls (gravity -0.404) leaving a trail of frost particles, and shatters into a burst of them when it is within 16
// units of the floor, or when its time is up; after that it is deleted.
void FrostStormIceShard::msg_run()
{
    if (f4C == 0 && frameNm < expireFrame) {
        vel.z += -0.403998971f;
        pos.x += vel.x;
        pos.y += vel.y;
        pos.z += vel.z;
        for (int i = 0; i < scale * 0.008333332837f * (scale * 4.072700977f); i++) {
            Point3 at;
            Point3 v;
            do {
                at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
            at.x *= 0.8540049791f;
            at.y *= 0.8540049791f;
            at.z *= 0.8540049791f;
            at.x += pos.x;
            at.y += pos.y;
            at.z += pos.z;
            do {
                v.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                v.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                v.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            v.x *= 1.078003883f;
            v.y *= 1.078003883f;
            v.z *= 1.078003883f;
            P_AddParticle(&froststormParticle3, &at, &v, 0.0f);
        }
        if (pos.z - worldFindHeight(world, pos, radius) < 16.0f)
            f4C = 1;
    } else {
        for (int i = 0; i < scale * scale * 4.072700977f; i++) {
            Point3 at;
            Point3 v;
            do {
                at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
            at.x *= 0.8540049791f;
            at.y *= 0.8540049791f;
            at.z *= 0.8540049791f;
            at.x += pos.x;
            at.y += pos.y;
            at.z += pos.z;
            do {
                v.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                v.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                v.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            v.x *= 10.78003883f;
            v.y *= 10.78003883f;
            v.z *= 10.78003883f;
            P_AddParticle(&froststormParticle3, &at, &v, 0.0f);
        }
        delete this;
    }
}
#endif

#ifdef NONMATCHING
void lightAdd(Light *l);
__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);
extern float D_00480984, D_00480988, D_0048098C, D_00480990, D_00480994, D_00480998;
// NONMATCHING draft from the asm, 52/255 aligned, 0x2f4 vs 0x40c (retail inlines the LightEffect ctor and the Light stores
// are in another order; the constants D_00480984..98 are declared, not yet named): a blue light (radius `scale` * D_00480984, clamped to [79, 300]) that
// follows the caster; when the caster's state bits 5-6 are 01 a second, bigger light effect (inlined LightEffect ctor in
// retail, called here) lasts 80 frames. f60 is dir * D_00480998.
FrostStormSpell::FrostStormSpell(Point3 pos, int delay, float scale, int count, GameObject *owner, Point3 dir)
    : GameObject(pos, 0, 0)
{
    float r = scale * D_00480984;
    if (r > 300.0f)
        r = 300.0f;
    if (r < 79.0f)
        r = 79.0f;
    float falloff = 1.0f / (r * r);
    f6C.first = 0;
    Point3 at = pos;
    Light *l = &light;
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = at;
    l->worldDirW = D_00480988;
    l->f10 = 150;
    l->radius = r;
    l->worldRadius = r;
    l->worldDirZ = falloff;
    l->intensity = falloff;
    l->colR = 0;
    l->colG = 128;
    l->colB = 255;
    l->worldCol[0] = 150;
    l->worldCol[1] = 0;
    l->worldCol[2] = 128;
    l->worldCol[3] = 255;
    l->mode = 0;
    lightAdd(l);
    f54 = scale;
    flags |= 1;
    if ((owner->flags & 0x60) == 0x20) {
        f50 = (int)((float)frameNm + D_0048098C);
        f4C = f50 + delay;
        new (blockAlloc(sizeof(LightEffect)))
            LightEffect(Point3(pos.x, pos.y, pos.z + 12.0f), 0.0f, 128.0f, 255.0f, 100.0f, 0.0f, 128.0f, 255.0f, 100.0f,
                        f54 + f54, 0.0f, D_00480990, 80.0f * 0.0166666675f, 0, 1);
    } else {
        f50 = 0;
        f4C = frameNm + delay;
    }
    *(int *)((char *)this + 0x1C) = 0;
    f58 = 1.0f;
    f5C = count;
    f60 = Point3(dir.x * D_00480998, dir.y * D_00480998, dir.z * D_00480998);
    listOnewayLink(&f6C, (ListHead *)owner, owner);
    objectAddToRunList(this);
}
#endif

#ifdef NONMATCHING
class RainOfFireSpell : public GameObject {
public:
    int f4C;
    int f50;
    float f54;
    float f58;
    int f5C;
    Point3 f60;
    ListHead f6C;
    Light light;           // 0x70
    char padA0[0xAC - 0xA0];
    int fAC;
    RainOfFireSpell(Point3 pos, int delay, float scale, int count, GameObject *owner, Point3 dir, AnimationHeader *snd);
    GameObject *clone();
    void msg_run();
};
extern float D_00480A04, D_00480A08, D_00480A0C, D_00480A10;
int soundPlaySequence(AnimationHeader *a, GameObject *o, float vol);
// NONMATCHING draft from the asm, 75/261 aligned, 0x30c vs 0x424: the same shape as the FrostStormSpell constructor (a light of radius `scale`
// clamped to [79, 300] that follows the caster, plus a second light effect when the caster's state bits 5-6 are 01), with an
// orange light and a sound `snd` started on the object (fAC, -1 without one).
RainOfFireSpell::RainOfFireSpell(Point3 pos, int delay, float scale, int count, GameObject *owner, Point3 dir,
                                 AnimationHeader *snd)
    : GameObject(pos, 0, 0)
{
    float r = scale * D_00480984;
    if (r > 300.0f)
        r = 300.0f;
    if (r < 79.0f)
        r = 79.0f;
    float falloff = 1.0f / (r * r);
    f6C.first = 0;
    Point3 at = pos;
    Light *l = &light;
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = at;
    l->colR = -0x60;
    l->colG = -0x60;
    l->colB = -0x60;
    l->worldCol[0] = -0x60;
    l->worldCol[1] = -0x60;
    l->worldCol[2] = -0x60;
    l->radius = r;
    l->worldRadius = r;
    l->worldDirW = 0.0f;
    l->worldDirZ = falloff;
    l->intensity = falloff;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    f54 = scale;
    flags |= 3;
    if ((owner->flags & 0x60) == 0x20) {
        f50 = (int)((float)frameNm + D_00480A04);
        f4C = f50 + delay;
        new (blockAlloc(sizeof(LightEffect)))
            LightEffect(Point3(pos.x, pos.y, pos.z + 12.0f), 255.0f, 128.0f, 0.0f, 100.0f, 255.0f, 128.0f, 0.0f, 100.0f,
                        f54 + f54, 0.0f, D_00480A08, 80.0f * 0.0166666675f, 0, 1);
    } else {
        f50 = 0;
        f4C = frameNm + delay;
    }
    *(int *)((char *)this + 0x1C) = 0;
    f58 = 1.0f;
    f5C = count;
    f60 = Point3(dir.x * D_00480A10, dir.y * D_00480A10, dir.z * D_00480A10);
    fAC = -1;
    if (snd)
        fAC = soundPlaySequence(snd, this, 1.0f);
    listOnewayLink(&f6C, (ListHead *)owner, owner);
    objectAddToRunList(this);
}

extern ParticleDef rainoffireCloud, rainoffireDrops;
void lightUpdatePosition(Light *l);
extern float D_00480A18;
void soundStopSound(int id);
// NONMATCHING draft from the asm, 185/394 aligned, 0x5ac vs 0x63c (the cloud particles' distance cap is a guess): the spell moves by f60 each frame and the radius f54 grows by f58 (f58 is 1
// until the spell ends, then D_00480A18). While f58 is 1 it rains five cloud particles from the top of the spell in a circle
// and five drops; every second it hurts every enemy of the caster in its box for `f5C` damage (attribute 0x15). When f4C
// passes it stops its sound and shrinks; below a radius of 12 it deletes itself.
void RainOfFireSpell::msg_run()
{
    if (f50 < frameNm) {
        pos.x = pos.x + f60.x;
        pos.y = pos.y + f60.y;
        pos.z = pos.z + f60.z;
        Point3 at = pos;
        f54 = f54 * f58;
        *(Point3 *)&light.x = at;
        lightUpdatePosition(&light);
        float lr = *(float *)((char *)this + 0x8C) * f58;
        light.radius = lr;
        light.worldRadius = lr;
        float inv = 1.0f / (lr * lr);
        light.worldDirZ = inv;
        light.intensity = inv;
        if (f58 == 1.0f) {
            for (int i = 0; i < 5; i++) {
                int a = eRand();
                float d = (int)eRand() * 0.0000152587890625f * f54;
                Point3 vel;
                do {
                    vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                    vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                    vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
                vel.x *= 10.0f;
                vel.y *= 10.0f;
                vel.z *= 10.0f;
                Point3 p(pos.x + icos(a) * d, pos.y + isin(a) * d, pos.z + 113.0f);
                P_AddParticle(&rainoffireCloud, &p, &vel, 0.0f);
            }
            for (int i = 4; i >= 0; i--) {
                int a = (short)eRand();
                float d = (int)eRand() * 0.0000152587890625f;
                Point3 p(icos(a) * (d * f54), isin(a) * (d * f54), 0.0f);
                p.z = 89.0f - (int)eRand() * 0.0000152587890625f * 20.0f;
                Point3 zero(0.0f, 0.0f, 0.0f);
                p.x += pos.x;
                p.y += pos.y;
                p.z += pos.z;
                P_AddParticle(&rainoffireDrops, &p, &zero, 0.0f);
            }
        }
        if (frameNm % 60 == 0) {
            Point3 lo(pos.x - f54, pos.y - f54, pos.z - f54);
            Point3 hi(pos.x + f54, pos.y + f54, pos.z + f54);
            GameObject *list[64];
            objectFindInBox(lo, hi, list, 64);
            Creature *caster = f6C.first ? (Creature *)((__listNode *)f6C.first)->object : 0;
            for (GameObject **p = list; *p; p++) {
                if (caster->isEnemy(*p)) {
                    item::description d;
                    for (int i = 0; i < 4; i++) {
                        if (d.attributes[i].type == -1 || d.attributes[i].type == 0x15) {
                            d.attributes[i].type = 0x15;
                            d.attributes[i].v2 = 0;
                            d.attributes[i].value = f5C;
                            d.attributes[i].v1 = f5C;
                            break;
                        }
                    }
                    GameObject *c2 = f6C.first ? (GameObject *)((__listNode *)f6C.first)->object : 0;
                    gameAttackResolver(*p, c2, (float)f5C, (float)f5C, 100000, 0, 0, 0, &d, false);
                }
            }
        }
        if (f4C < frameNm) {
            soundStopSound(fAC);
            fAC = -1;
            f58 = D_00480A18;
            if (f54 < 12.0f)
                delete this;
        }
    }
}
#endif

#ifdef NONMATCHING
// Draft, 46/120 aligned, 0x1e0 vs 0x1e8:retail clamps in two full branches (fB8 set: [-255, 255], else [0, 255]) and keeps `this`
// in a3, stores the three colours right after their clamp and uses another statement order for the light's fields; the position is
// a 12-byte copy of a Point3 temporary (`owner->pos + Point3(0, 0, 36)`) into light.x.
// A light that changes its colour (f8C..f98 plus the steps f9C..fA8) and size (fAC plus fB0) every frame, sits above its owner
// and goes out at frame fB4. With fB8 set the colours may go negative (the light then darkens).
void LightEffect::msg_run()
{
    f8C += f9C;
    f90 += fA0;
    f94 += fA4;
    f98 += fA8;
    fAC += fB0;
    if (fB8) {
        f8C = f8C < -255.0f ? -255.0f : f8C;
        f90 = f90 < -255.0f ? -255.0f : f90;
        f94 = f94 < -255.0f ? -255.0f : f94;
    } else {
        f8C = f8C < 0.0f ? 0.0f : f8C;
        f90 = f90 < 0.0f ? 0.0f : f90;
        f94 = f94 < 0.0f ? 0.0f : f94;
    }
    f8C = f8C > 255.0f ? 255.0f : f8C;
    f90 = f90 > 255.0f ? 255.0f : f90;
    f94 = f94 > 255.0f ? 255.0f : f94;
    light.colR = light.worldCol[0] = (int)f8C;
    light.colG = light.worldCol[1] = (int)f90;
    light.colB = light.worldCol[2] = (int)f94;
    light.f10 = light.worldCol[3] = (int)f98;
    light.radius = fAC;
    light.intensity = light.worldDirZ = 1.0f / (fAC * fAC);
    light.worldRadius = fAC;
    GameObject *owner = 0;
    if (f88.first)
        owner = (GameObject *)f88.first->object;
    if (owner)
        *(Point3 *)&light.x = owner->pos + Point3(0, 0, 36.0f);
    if (!(frameNm < fB4))
        delete this;
}
#endif

extern ParticleDef flyingIcePuffParticle;
extern ParticleDef iceHitParticle;

// A random point of the unit ball (the first one of the random cube that falls inside).
static inline Point3 randomUnitDirection(GameObject *o)
{
    Point3 dir;
    do {
        dir.x = (int)o->eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        dir.y = (int)o->eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        dir.z = (int)o->eRand() * 0.0000152587890625f * 2.0f - 1.0f;
    } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
    return dir;
}

extern ParticleDef fireParticle_007D5FC0;
extern float D_004807F0;

#ifdef NONMATCHING
// Draft, 93/178 aligned, 0x2a8 vs 0x2c8: the calls and the random direction loop are right; retail keeps the shadow-point count
// in s7 and the matrix in fp (ours s5/s7) and spends eight more instructions in the loops (the global generator state is kept in
// a register across the three particles in a way this order of statements does not reproduce).
extern unsigned int eRandState;
extern float D_00480914;                // how fast the dust of a weapon flies

// One step of GameObject::eRand(), on the global state.
static inline unsigned int eRandStep()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

// crispyCritterEffect below is a draft too: 71/210 aligned, 0x304 vs 0x348; the logic is the m2c reading of retail (the six
// random steps and the particle call), but retail keeps more constants in float registers across the loops (f27 = D_00480820
// from the start) and numbers the saved registers differently.
extern ParticleDef crispyCritterParticle;
extern float D_00480820;
extern float D_00480824;
extern float D_00480828;
extern float D_0048082C;
extern float D_00480830;

// Burns a creature to a crisp: embers at its shadow points, as many as the cubed size of the point's neighbourhood allows,
// flung out with a random velocity and pushed sideways by `drift` along the heading when that is not 0.
void crispyCritterEffect(GameObject *o, _modelHeader *model, AnimationState *anim, Point3 at, short heading, float scale,
                         float drift)
{
    if (model) {
        float acc = 0.0f;
        o->flags |= 2;
        int count = modelGetNmShadowPoints(model);
        for (int i = 0; i < count; i++) {
            Point3 p;
            float f;
            modelGetShadowPos(model, anim, at, heading, i, &p, &f, 0, scale);
            acc += f * f * f;
            while (acc > 0.0f) {
                acc -= D_0048082C;
                Point3 start;
                Point3 vel;
                float s = f * D_00480824 * D_00480828;
                start.x = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
                start.y = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
                start.z = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
                start.x += p.x;
                start.y += p.y;
                start.z += p.z;
                vel.x = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * D_00480820;
                vel.y = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * D_00480820;
                vel.z = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * D_00480830;
                if (drift != 0.0f) {
                    Point3 push;
                    push.x = icos(heading) * drift;
                    push.y = isin(heading) * drift;
                    push.z = 0;
                    start.x += push.x;
                    start.y += push.y;
                    start.z += push.z;
                }
                P_AddParticle(&crispyCritterParticle, &start, &vel, 0.0f);
            }
        }
    }
}

// Turns a weapon into dust: three dust particles at each point of its shadow, thrown out in random directions.
void fxWeaponToDust(_modelHeader *holder, _modelHeader *weapon, AnimationState *anim, Point3 at, short heading, float scale,
                    float unused, int attach)
{
    Matrix34 mat;
    Matrix34 turn;
    modelGetAttachmentMatrix(holder, anim, weapon->weaponAttach + attach, &mat, scale);
    matMakeTransYaw(&turn, at, heading + 0x4000);
    matMul(&mat, &mat, &turn);
    int count = modelGetNmShadowPoints(weapon);
    for (int i = 0; i < count; i++) {
        Point3 p;
        float f;
        modelGetShadowPos(weapon, &mat, i, &p, &f);
        for (int k = 0; k < 3; k++) {
            Point3 dir;
            do {
                dir.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                dir.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                dir.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
            dir.x *= D_00480914;
            dir.y *= D_00480914;
            dir.z = dir.z * D_00480914 - 4.0f;
            Point3 start;
            start.x = (float)((int)(eRandStep() % 6) - 3) + p.x;
            start.y = (float)((int)(eRandStep() % 6) - 3) + p.y;
            start.z = (float)((int)(eRandStep() % 6) - 3) + p.z;
            P_AddParticle(&fxDust, &start, &dir, 0.0f);
        }
    }
}
#endif

extern ParticleDef fireElementalBurstParticle;

#ifdef NONMATCHING
// Draft, 114/222 aligned, 0x370 vs 0x378: retail tests the budget only after each spark (`if (acc > 0) do {...} while (budget > 0
// && acc > 0)`, which came out smaller, 0x360) and orders the additions of the start point differently. Same shape as
// crispyCritterEffect.
// Draft of a fire elemental's burst of sparks (like crispyCritterEffect): while the budget (`amount` of 113) lasts, picks a random
// point of the shadow of its model and throws sparks there for as long as the size of that point (squared, kept in the state)
// lasts, each with a random start around the point, a random velocity and a random particle parameter.
void fxRunCreatureFireBurst(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state,
                            float amount, float scale, float drift)
{
    // The start of FxCreatureState (still padding in creature.h; naming the fields there no longer moves Creature::msg_poke).
    struct BurstState {
        int point;
        float left;
    } *burst = (BurstState *)state;
    if (!gameCloseToCamera(&at))
        return;
    if (!model)
        return;
    if (amount > 1.0f)
        amount = 1.0f;
    int budget = (int)(amount * 113.0f);
    int count = modelGetNmShadowPoints(model);
    if (!count)
        return;
    Point3 push(icos(heading) * drift, isin(heading) * drift, 0.0f);
    at.x += push.x;
    at.y += push.y;
    while (budget > 0) {
        Point3 p;
        float f;
        burst->point = (int)eRandStep() % count;
        modelGetShadowPos(model, anim, at, heading, burst->point, &p, &f, 0, scale);
        burst->left = f * f;
        while (burst->left > 0.0f && budget > 0) {
            burst->left -= 28315000.0f;
            budget--;
            float s = f * 0.00001f * 35.35f;
            Point3 start;
            Point3 vel;
            start.x = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
            start.y = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
            start.z = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
            start.x += p.x;
            start.y += p.y;
            start.z += p.z;
            vel.x = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * 40.6f;
            vel.y = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * 40.6f;
            vel.z = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * 40.6f;
            P_AddParticle(&fireElementalBurstParticle, &start, &vel, (int)eRandStep() * 0.0000152587890625f * 0.4f);
        }
    }
}
#endif

#ifdef NONMATCHING
// Draft, 135/208 aligned, 0x318 vs 0x340: retail's frame has one more Point3 slot (0x20, unused) between the two direction
// variables (0 and 0x10) and the position copy (0x30), and reads the count signed (`lh`) at the start but unsigned (`lhu`) at the
// end, where it tests `(short)(f4C - 1) <= 0`; the two random loops write straight into `vel` and `at`.
// Draft of the flame: its glow sprite (fading over the first 20 and the last 20 frames of its 100), then two sparks per frame
// thrown from random points around it, and it deletes itself when the count runs out.
void Fire::msg_run()
{
    Point3 vel;
    Point3 at;
    int alpha = 60;
    if (f4C < 20)
        alpha = 60 - (20 - f4C) * 3;
    else if (f4C >= 81)
        alpha = (100 - f4C) * 3;
    P_FaceSprite(pos, 5.0f, isin(frameNm << 10) * 250.0f + 8000.0f, 0xFF, 0x96, 0, alpha, haloTexture2, 0, 0);
    for (int i = 0; i >= -1; i--) {
        do {
            vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
        vel.x *= 2.0f;
        vel.y *= 2.0f;
        vel.z = vel.z * 2.0f + D_004807F0;
        do {
            at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
        at.x *= 2.0f;
        at.y *= 2.0f;
        at.z *= 2.0f;
        if (at.z < 0.0f)
            at.z = -at.z;
        at.x += pos.x;
        at.y += pos.y;
        at.z += pos.z;
        P_AddParticle(&fireParticle_007D5FC0, &at, &vel, 0.0f);
    }
    f4C--;
    if (f4C <= 0)
        delete this;
}
#endif

#ifdef NONMATCHING
// Draft, same size, 143/158 aligned: only the allocation of the saved registers differs (retail: s2 = the copy of the direction,
// s3 = the particle velocity, s4 = &pos, s5 = the particle definition, s6 = the direction being drawn; ours rotates them), the
// stack layout (velocity at 0x10, copy at 0x20, direction at 0x30) is right.

// A flying block of ice leaves a trail of puffs for its first 90 frames; once it has hit something (up to three times) it
// throws 30 ice particles in random directions around it.
void PhIce::msg_run()
{
    Point3 drift;
    drift.x = body.vel.x * body.invMass;
    drift.y = body.vel.y * body.invMass;
    drift.z = body.vel.z * body.invMass;
    if (f248++ < 90) {
        if ((eRand() & 7) == 0)
            P_AddParticle(&flyingIcePuffParticle, &pos, &drift, 0.0f);
    }
    if (f230 && f24C < 3) {
        for (int i = 29; i >= 0; i--) {
            Point3 vel;
            Point3 unit = randomUnitDirection(this);
            float speed = (int)eRand() * 0.0000152587890625f * 20.0f;
            vel.x = unit.x * speed;
            vel.y = unit.y * speed;
            vel.z = unit.z * speed * 0.25;
            if (vel.z < 0.0f)
                vel.z = -vel.z;
            vel.x += drift.x;
            vel.y += drift.y;
            P_AddParticle(&iceHitParticle, &pos, &vel, 0.0f);
        }
        f24C++;
    }
    PhProp::msg_run();
}
#endif

extern const char D_0046CFD0[];         // "swsh_arrow%d.anm"
extern const char D_00485098[];         // "fx.lmp"

#ifdef NONMATCHING
// Draft without the Sparks branch's constructor call (see below): with it 99/154 aligned, 0x25c vs 0x268; the frame and the calls are right; retail keeps both 4.0 and 100.0 in saved registers
// (f23, f22: four saved floats, ours three) because it loads 100.0 before the first icos call, so the two `* 100` are not
// adjacent in its source; the arrow's x/y (icos/isin times 4, then times 100 after the random z) are held in f21/f20.

// Every `f4E` frames the trap shoots: kind 0 a spray of sparks along its heading, kind 1 a random one of five arrows (with its
// swish sound) fanned 500 units around the heading.
void MissileTrap::msg_run()
{
    if (frameNm % f4E == 0) {
        if (f4C == 0) {
            float dx = icos(heading) * 240.0f;
            float dy = isin(heading) * 240.0f;
            Point3 vel;
            vel.x = dx;
            vel.y = dy;
            vel.z = 0;
            // new (blockAlloc(sizeof(Sparks))) Sparks(pos, vel, 0, 0, 0, 25, 12, 0, 80): declaring the constructor
            // `Sparks(Point3, Point3, Creature *, _vagHeader *, _vagHeader *, int, int, int, int)` in gameobject.h breaks
            // playerPlayRandomIdle (the last function of player.cpp), so it is left out until that one is isolated.
        } else if (f4C == 1) {
            int ang = heading + eRand() % 1000 - 500;
            float dx = icos(ang) * 4.0f;
            float dy = isin(ang) * 4.0f;
            int up = eRand() % 60 - 30;
            dx *= 100.0f;
            dy *= 100.0f;
            Point3 vel;
            vel.x = dx;
            vel.y = dy;
            vel.z = (float)up;
            char name[0x50];
            sprintf(name, D_0046CFD0, eRand() % 5 + 1);
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00485098, name), this, 1.0f);
            new (blockAlloc(sizeof(MissileWeapon))) MissileWeapon(0, (_modelHeader *)item::globalItem[0].resource0,
                                                                  (_texture *)item::globalItem[0].resource1, pos, vel,
                                                                  ang - 0x4000, 0, 0, 0, 2, 8, 0, 0, 100, 4, 0);
        }
    }
}
#endif

extern const char D_0046D080[];         // "fire%d.tex"

#ifdef NONMATCHING
// Draft, 50/123 aligned, 0x1c8 vs 0x1ec: retail keeps each sprite's offset (0, 0, 8) in memory and reads its x back through a
// pointer (`lwc1 $f0,0(a1)`) while the y and z of the position are added directly, with the 0x100 frame that implies (ours folds
// the zeros away); what does that is not found (an inlined helper taking the offset by pointer?). The `short f54` of FireEffect is
// read signed (`lh`).
// A flickering flame: two sprites, an orange one on top of a glowing yellow halo; both fade out over the last 32 frames.
void FireEffect::msg_draw()
{
    char name[32];
    sprintf(name, D_0046D080, f56);
    ResourceMap map((char *)D_00485098, name);
    _texture *tex = (_texture *)map.get();
    int alpha = 128;
    if (f50 != 0 && f50 < 32)
        alpha -= (32 - f50) * 4;
    int halo = 48;
    Point3 *p = &pos;
    Point3 up;
    up.x = 0;
    up.y = 0;
    up.z = 8.0f;
    Point3 at;
    at.x = p->x + up.x;
    at.y = p->y;
    at.z = p->z + up.z;
    P_FaceSprite(at, 5.0f, f54 + isin(frameNm << 10) * 250.0f, 0x8B, 0x64, 0x6A, alpha, tex, 0x2000, 3);
    Point3 up2;
    up2.x = 0;
    up2.y = 0;
    up2.z = 8.0f;
    Point3 at2;
    at2.x = p->x + up2.x;
    at2.y = p->y;
    at2.z = p->z + up2.z;
    if (alpha < halo)
        halo = alpha;
    P_FaceSprite(at2, 10.0f, (f54 + 5000) + isin(frameNm << 10) * 250.0f, 0xFF, 0x96, 0, halo, haloTexture2, 0, 2);
}
#endif

struct fxBallLightningState;

// What is left of the ball lightning effect: only a big local buffer.
void fxRunBallLightning(fxBallLightningState *state, GameObject *from, GameObject *to, Point3 at, float size, int a, int b)
{
    char scratch[0x320];
}

#ifdef NONMATCHING
// Draft, 34/122 aligned, 0x1c4 vs 0x1e8 bytes. Retail inlines IceChunk's constructor here (writing `inline` before the definition
// of IceChunk::IceChunk above gives that shape, but then the listed out-of-line constructor disappears, so the draft is built
// with the call: 0x178). Retail also keeps the shadow-point count and `anim` on the stack, holds a fourth float (f23 = 0.0) and
// reads push.x through a pointer register (s7) while y and z are sp-relative; the permuter (2 min) found nothing.
// A creature turning to ice: twenty ice chunks, one every twentieth of the way round the points of its model's shadow, pushed
// sideways by `drift` along its heading when that is not 0.
void fxRunCreatureIce(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                      float scale, float drift)
{
    int step = modelGetNmShadowPoints(model) / 20;
    int idx = 0;
    for (int n = 20; n > 0; n--) {
        Point3 p;
        float f;
        idx = (idx + step) % modelGetNmShadowPoints(model);
        modelGetShadowPos(model, anim, at, heading, idx, &p, &f, 0, scale);
        if (drift != 0.0f) {
            Point3 push;
            push.x = icos(heading) * drift;
            push.y = isin(heading) * drift;
            push.z = 0.0f;
            p.x += push.x;
            p.y += push.y;
            p.z += push.z;
        }
        new (blockAlloc(sizeof(IceChunk))) IceChunk(p, 0);
    }
}
#endif

extern const char D_0046D060[];         // "expl_ice%d.anm"
extern "C" int sprintf(char *dst, const char *fmt, ...);
void soundPlaySequence(AnimationHeader *anim, Point3 at, float volume);

#ifdef NONMATCHING
// Draft, 122/174 aligned, 0x2b4 vs 0x2b8 with LooseIceChunk's constructor `inline` (retail inlines it here, like IceChunk's in
// fxRunCreatureIce; as a plain call it is 0x240 and the listed out-of-line constructor would vanish with `inline`). What is left:
// retail adds `push` to p in the order z, x, y with p read before push is stored, and numbers the saved registers differently
// (step s5, index s7, &p s6). The permuter can't parse syncRand().
// A creature turning to ice: the shatter sound, then `n` ice chunks (of random look) at the points of its model's shadow, stepping
// through them evenly, pushed sideways by `drift` along its heading when that is not 0.
void fxCreatureToIce(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float n,
                     float scale, float drift)
{
    int count = (int)n;
    int step = modelGetNmShadowPoints(model) / count;
    char name[64];
    sprintf(name, D_0046D060, (unsigned)syncRand() % 3 + 1);
    soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00485098, name), at, 1.0f);
    if (step == 0)
        return;
    int idx = 0;
    for (; count > 0; count--) {
        Point3 p;
        float f;
        idx = (idx + step) % modelGetNmShadowPoints(model);
        modelGetShadowPos(model, anim, at, heading, idx, &p, &f, 0, scale);
        int look = 2;
        int r = (unsigned short)((unsigned)syncRand() % 10);
        if (r)
            look = r < 3 ? 3 : 4;
        if (drift != 0.0f) {
            Point3 push(icos(heading) * drift, isin(heading) * drift, 0.0f);
            p += push;
        }
        new (blockAlloc(sizeof(LooseIceChunk))) LooseIceChunk(p, look);
    }
}
#endif

extern ParticleDef vaporParticle;

#ifdef NONMATCHING
// Draft, 135/219 aligned, 0x34c vs 0x374, built with --cflag=-finline-functions (retail inlines PhIce's constructor here, see the
// progress log). Retail reloads x, y, z from `vel` after the random loop and computes the sum of squares again for the rsqrt
// (ours reuses the loop test's value), numbers the model / counter registers the other way round and keeps the vapour particle's
// address in s6. Once the ice sheet
// of the level has been broken, the block shatters into one flying piece of ice for every second part of its model (each
// with a random velocity and a trail of vapour puffs thrown in random directions), and deletes itself.
void Ice::msg_run()
{
    Point3 vel;
    if (!scriptGetGameState((char *)D_0046D070))
        return;
    _modelHeader *model = (_modelHeader *)lumpFindResource(f4C, f58);
    for (int i = 0; i < model->nmParts; i += 2) {
        PhIce *chunk = new (blockAlloc(sizeof(PhIce))) PhIce(pos, f4C, f58, f5C, 1 << i, 0x614);
        if (chunk) {
            chunk->f234 = 0x14;
            chunk->body.vel.x = ((int)eRand() * 0.0000152587890625f - 0.5f) * 5.0f;
            chunk->body.vel.y = -100.0f - (int)eRand() * 0.0000152587890625f * 200.0f;
            chunk->f30 = (int)eRand() * 0.0000152587890625f * 200.0f + 100.0f;
            chunk->initStuff(0x614);
        }
        for (int j = 0; j >= -1; j--) {
            do {
                vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
            float inv = 1.0f / sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
            vel.z *= inv;
            vel.x *= inv;
            vel.y *= inv;
            float speed = (int)eRand() * 0.0000152587890625f * 10.0f * 35.0f;
            vel.z = 0.0f;
            vel.y *= speed;
            vel.x = vel.x * speed * 0.005f;
            if (vel.y > vel.z)
                vel.y = -vel.y;
            P_AddParticle(&vaporParticle, &chunk->pos, &vel, vel.z);
        }
    }
    delete this;
}
#endif

extern ParticleDef splashParticle_0042AE10;
extern unsigned int eRandState;

// A random point of the unit ball, from the global generator.
static inline Point3 randomBallPoint()
{
    Point3 dir;
    do {
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        dir.x = (int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        dir.y = (int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        dir.z = (int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
    } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
    return dir;
}

#ifdef NONMATCHING
// Draft, same size (0x31c), 174/199 aligned: only the stack slots (retail puts the Point3 temporary of the result at 0x50 and
// `off` at 0x60, ours the other way round) and the order of the two constants held in registers differ.
// A splash of 407 droplets at `at`: each one starts at a random point of a disc of radius 19.11 around it and flies with a random
// velocity (flattened sideways, thrown upwards), its particle parameter shrinking the faster it goes up.
void fxWaterSplash(Point3 at, float unused)
{
    int i = 0;
    do {
        Point3 vel = randomBallPoint();
        Point3 p = randomBallPoint();
        i++;
        p.z = 0.0f;
        Point3 off(p.x * 19.11f, p.y * 19.11f, 0.0f);
        p = Point3(off.x + at.x, off.y + at.y, at.z);
        vel.x *= 40.4f;
        vel.y *= 40.4f;
        vel.z = (vel.z + 1.2f) * 14.4f;
        P_AddParticle(&splashParticle_0042AE10, &p, &vel, 1.0f - vel.z * 3.03f * 0.01f);
    } while (i < 407);
}
#endif

void lightAdd(Light *l);
__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);

#ifdef NONMATCHING
// Draft, 135/158 identical (148 aligned), same size: only the order of the light's stores (retail: worldDirZ, worldDirW,
// worldCol, radius, worldRadius, intensity, col, mode) and of the five multiplications of the steps (retail: fB0 first, the alpha
// step last) differs. `l` and `owners` are pointers because retail takes &light and &f88 early. src/perm hints the farm.
// A light of colour (r, g, b, a) and radius `radius` that moves to colour (r2, g2, b2, a2) and radius `radius2` over `seconds`
// (at least one frame), optionally following `owner`.
LightEffect::LightEffect(Point3 pos, float r, float g, float b, float a, float r2, float g2, float b2, float a2, float radius,
                         float radius2, float sortKey, float seconds, GameObject *owner, int flag)
    : GameObject(pos, 0, 0)
{
    Point3 here = pos;
    short cr = (int)r;
    short cg = (int)g;
    short cb = (int)b;
    short ca = (int)a;
    float falloff = 1.0f / (radius * radius);
    Light *l = &light;
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = here;
    l->worldDirW = sortKey;
    l->worldDirZ = falloff;
    l->worldCol[0] = cr;
    l->worldCol[1] = cg;
    l->worldCol[2] = cb;
    l->worldCol[3] = ca;
    l->radius = radius;
    l->worldRadius = radius;
    l->intensity = falloff;
    l->colR = cr;
    l->colG = cg;
    l->colB = cb;
    l->f10 = ca;
    l->mode = 0;
    lightAdd(l);
    ListHead *owners = &f88;
    owners->first = 0;
    flags |= 3;
    if (owner)
        listOnewayLink(owners, (ListHead *)owner, owner);
    f8C = r;
    f90 = g;
    f94 = b;
    f98 = a;
    fAC = radius;
    int frames = 1;
    int wanted = (int)(seconds * 60.0f);
    if (wanted > 0)
        frames = wanted;
    fB4 = frameNm + frames;
    float inv = 1.0f / frames;
    fB0 = (radius2 - radius) * inv;
    f9C = (r2 - r) * inv;
    fA0 = (g2 - g) * inv;
    fA4 = (b2 - b) * inv;
    fA8 = (a2 - a) * inv;
    objectAddToRunList(this);
    fB8 = flag;
}
#endif

// Puts attribute `type` with `amount` into the first free slot of the description (or the one that already has that type).
static inline void setAttribute(item::description *d, int type, int amount, int amount1)
{
    for (int n = 0; n < 4; n++) {
        if (d->attributes[n].type == -1 || d->attributes[n].type == type) {
            d->attributes[n].type = type;
            d->attributes[n].value = amount;
            d->attributes[n].v1 = amount1;
            d->attributes[n].v2 = 0;
            break;
        }
    }
}

extern ParticleDef snowParticle2;

#ifdef NONMATCHING
// Draft, 158/279 aligned, 0x450 vs 0x464: retail walks p, v and pos through pointer copies (s3..s5, three more saved registers,
// frame 224 vs ours 208) and orders the two locals dir (0x30) / at (0x20) the other way; the unused normalised `dir` is kept
// because retail computes it. Constants: 12.129 = D_004806E0, 0.05 = D_004806E4.
// Flies on for f6C frames; when it hits something (bit 3: a StaticFire with the sprite's strength, bit 4: a burst of 128 snow
// particles thrown back off the surface) it goes out (bit 1) or when its time or its flight is over (bit 0).
void DummyDamager::msg_run()
{
    if ((short)--f6C > 0) {
        int hit = move(f54);
        if (!hit)
            return;
        if (hit == 1) {
            if (f60 & 8) {
                Point3 dir(f54.x, f54.y, f54.z);
                float inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
                dir.x *= inv;
                dir.y *= inv;
                dir.z *= inv;
                Point3 at(pos.x, pos.y, pos.z);
                float life = ((int)eRand() * 0.0000152587890625f * 6.0f + 2.0f) * 60.0f;
                new (blockAlloc(sizeof(StaticFire))) StaticFire(at, life, (int)life, 0.5f);
            }
            if (f60 & 0x10) {
                Point3 p, v;
                Point3 *pp = &p;
                Point3 *pv = &v;
                Point3 *at = &pos;
                for (int i = 0; i < 128; i++) {
                    do {
                        p.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                        p.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                        p.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                    } while (p.x * p.x + p.y * p.y + p.z * p.z > 1.0f);
                    pp->x *= 10.0f;
                    p.y *= 10.0f;
                    p.z *= 10.0f;
                    pp->x += at->x;
                    p.y += at->y;
                    p.z += at->z;
                    do {
                        v.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                        v.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                        v.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
                    pv->x = pv->x * 12.129f - f54.x * 0.05f;
                    v.y = v.y * 12.129f - f54.y * 0.05f;
                    v.z = (v.z * 12.129f + 10.0f) - f54.z * 0.05f;
                    P_AddParticle(&snowParticle2, &p, &v, 0.0f);
                }
            }
            if (f60 & 2)
                delete this;
            else if (f60 & 1)
                delete this;
        } else if (f60 & 1)
            delete this;
    } else
        delete this;
}
#endif

#ifdef NONMATCHING
// Draft, 85/117 aligned, 0x1e8 vs 0x1e4: the logic, the description's constructor (inline) and the call are right; retail's two
// attribute loops walk two pointers (&attr[n] and &attr[n].v2, `sh t1,0(a0); sh a3,-2(a0); sh a3,-4(a0)`) with the counter, ours
// index off a base register; with a walking `attribute *` or the loops written out in the function it gets worse (81/116, 80/116).
// What the damager does to what it touches: a creature is hit only if it is an enemy of the damager's owner; the damage
// is gameAttackResolver's, with an item description that carries the effect asked for in f60 (bit 4: attribute 0x16, bit 3:
// 0x15, worth `f68` and used up once).
void DummyDamager::msg_collision(GameObject *other)
{
    if (other->flags & 0x40)
        return;
    if (other->flags & 0x20) {
        if (!((Creature *)other)->isEnemy((GameObject *)f4C.first->object))
            return;
    }
    item::description desc;
    if (f60 & 0x10) {
        setAttribute(&desc, 0x16, (int)f68, (int)f68);
        f68 = 0;
    } else if (f60 & 8) {
        setAttribute(&desc, 0x15, (int)f68, (int)f68);
        f68 = 0;
    }
    GameObject *owner = 0;
    if (f4C.first)
        owner = (GameObject *)f4C.first->object;
    gameAttackResolver(other, owner, f68, f68, 1000000, 0, 0, f64, &desc, false);
}
#endif

#ifdef NONMATCHING
// Draft, 97/166 aligned, 0x2b4 vs 0x280: same structure as DummyDamager::msg_collision (four inline attribute loops, retail's
// walk two pointers, ours index off a base register, which also costs the extra instructions).
// Every 20 frames the fire burns what it touches: a player (attribute 0x15 worth 2 or 3 on the two harder difficulties,
// 1 otherwise) or a creature (worth 8); nothing when the fire's owner is a player and the victim is one too.
void LooseFire::msg_collision(GameObject *other)
{
    if (frameNm % 20 != 0)
        return;
    int victimFlags = other->flags;
    __listNode *node = f4C.first;
    if (node && (((GameObject *)node->object)->flags & 0x40)) {
        if (victimFlags & 0x40)
            return;
    }
    item::description desc;
    if (victimFlags & 0x40) {
        if (gameDifficulty == 2)
            setAttribute(&desc, 0x15, 2, 2);
        else if (gameDifficulty == 3)
            setAttribute(&desc, 0x15, 3, 3);
        else
            setAttribute(&desc, 0x15, 1, 1);
    } else if (victimFlags & 0x20) {
        setAttribute(&desc, 0x15, 8, 8);
    }
    gameAttackResolver(other, 0, 0.0f, 0.0f, 10000000, 0, 0, 0x100C040, &desc, false);
}
#endif

#ifdef NONMATCHING
#include "cloudgiant.h"
float gameDifficultyScale();
void P_MoveLightning(int id, Point3 from, Point3 to, int alpha, int width);
void soundStopSound(int id);
// NONMATCHING draft, 125/245 aligned, size 0x3dc vs 0x3e8; structure from the asm, the attack description (attribute 0x18) is a guess. Every other frame (while its time lasts) each bolt reaches from the cloud towards its target
// as far as f54 allows (f54 grows to 500 and shrinks again after endFrame); a creature on the way (bit 0x40 set, hit before the
// end) is struck. When the time is over and the bolts have faded, the thunder stops and the object is deleted (vtable slot 3).
void BoltGoRound::msg_run()
{
    if (frameNm >= endFrame) {
        f54 -= 15.0f;
        if (f54 < 0.0f)
            f54 = 0.0f;
    } else if (f54 < 500.0f) {
        f54 += 15.0f;
    }
    for (int i = frameNm & 1; i < nmBolts; i += 2) {
        Point3 from = pos;
        Point3 d;
        d.x = targets[i].x - from.x;
        d.y = targets[i].y - from.y;
        d.z = targets[i].z - from.z;
        float dist = d.x * d.x + d.y * d.y + d.z * d.z;
        float inv = 1.0f / __builtin_sqrtf(dist);
        float reach = f54;
        if (dist * inv < reach)
            reach = dist * inv;
        Point3 step;
        step.x = d.x * inv * reach;
        step.y = d.y * inv * reach;
        step.z = d.z * inv * reach;
        Point3 end;
        end.x = from.x + step.x;
        end.y = from.y + step.y;
        end.z = from.z + step.z;
        if (frameNm < endFrame) {
            GameObject *hit = 0;
            float t = worldHitscanWithObjects(world, from, step, 1.1f, this, &hit, 3, 1);
            if (hit && (hit->flags & 0x40) && t < 1.0f) {
                end = hit->pos;
                item::description desc;
                gameDifficultyScale();
                setAttribute(&desc, 0x18, 1, 1);
                gameAttackResolver(hit, 0, 0.0f, 0.0f, 100000, 0, 0, 0, &desc, false);
            }
        }
        P_MoveLightning(bolts[i], from, end, 0x5E, 0);
    }
    if (endFrame < frameNm && f54 == 0.0f) {
        soundStopSound(sound);
        delete this;
    }
}
#endif

extern ParticleDef gasParticle;

#ifdef NONMATCHING
// NONMATCHING draft, 160/296 aligned, size 0x438 vs 0x4ac; structure from the asm (same shape as dustCloud::msg_run).
// Until f5C it puffs out f60 / 10 gas particles a frame from random points within f64 units (the radius grows towards f60);
// every 30 frames it poisons (attribute 0x17 worth f6C) everything in its box that its owner considers an enemy.
void poisonGasSpell::msg_run()
{
    if (frameNm < f5C) {
        if (f64 < (float)f60)
            f64 += 0.5f;
        for (int i = 0; i < f60 / 10; i++) {
            Point3 at;
            Point3 vel;
            do {
                at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
            at.x = at.x * f64;
            at.y = at.y * f64;
            at.z = at.z * f64;
            at.x = at.x + pos.x;
            at.y = at.y + pos.y;
            at.z = at.z + pos.z;
            do {
                vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
            vel.x *= 5.0f;
            vel.y *= 5.0f;
            vel.z *= 5.0f;
            P_AddParticle(&gasParticle, &at, &vel, 0.0f);
        }
        if (frameNm % 30 == 0 && f4C.first) {
            Point3 lo, hi;
            lo.x = pos.x - f64;
            lo.y = pos.y - f64;
            lo.z = pos.z - f64;
            hi.x = pos.x + f64;
            hi.y = pos.y + f64;
            hi.z = pos.z + f64;
            GameObject *list[64];
            objectFindInBox(lo, hi, list, 64);
            GameObject **p = list;
            if (list[0]) {
                do {
                    GameObject *o = *p;
                    Creature *owner = (Creature *)f4C.first->object;
                    if (owner->isEnemy(o)) {
                        item::description desc;
                        setAttribute(&desc, 0x17, f6C, f6C);
                        gameAttackResolver(o, 0, 0.0f, 0.0f, 100000, 0, 0, 0, &desc, false);
                    }
                    p++;
                } while (*p);
            }
        }
    } else {
        delete this;
    }
}
#endif

extern ParticleDef particleBloodDrop;
extern ParticleDef particleEctoDrop;
extern ParticleDef particleSlimeDrop;
extern const char D_0046CF38[];
void floorAdd(Point3 pos, short heading, float size, int a, int b);

#ifdef NONMATCHING
// NONMATCHING draft from the asm, 149/326 aligned, size 0x44c vs 0x518; floorAdd's arguments are guessed (retail also passes 12.0f).
// A chunk of gore tumbling about: it drips blood (ecto with bit 1, slime with bit 2) while it rises, splats a decal on the
// floor when it lands hard (and once more when it comes to rest), and squelches as it bounces.
void GutChunk::msg_run()
{
    PhProp::msg_run();
    Point3 here = pos;
    if (body.vel.z > 1.0f) {
        if (eRand() % 3 == 0 && g_BloodLevel) {
            Point3 at = here;
            Point3 still;
            still.x = 0.0f;
            still.y = 0.0f;
            still.z = 0.0f;
            if (f248 & 4)
                P_AddParticle(&particleSlimeDrop, &at, &still, 0.0f);
            else if (f248 & 2)
                P_AddParticle(&particleEctoDrop, &at, &still, 0.0f);
            else
                P_AddParticle(&particleBloodDrop, &at, &still, 0.0f);
        }
    }
    float floorZ = worldFindHeight(world, here, 8.0f);
    Point3 where = here;
    where.z = floorZ;
    if ((f248 & 9) == 1 && floorZ < pos.z) {
        if (-10000.0f < floorZ && ((f24C > -1.0f && body.vel.z < -1.0f) || (f24C > -2.0f && body.vel.z < -2.0f))) {
            int kind = (f248 & 4) ? 4 : (f248 & 2) ? 7 : 1;
            short h = eRand();
            floorAdd(where, h, (float)(kind + (eRand() & 1)), 0, 0);
        }
    }
    if (f24C < 0.0f && body.vel.z > 0.0f) {
        if (f24C < -1.0f)
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00485098, (char *)D_0046CF38), this, 0.5f);
        if (!(f248 & 1) && f25C != 0) {
            int n = f25C - 1;
            if (!(f248 & 8) && floorZ < pos.z && -10000.0f < floorZ) {
                int kind = (f248 & 4) ? 4 : (f248 & 2) ? 7 : 1;
                short h = eRand();
                eRand();
                floorAdd(where, h, (float)kind, 0, 0);
                n = f25C - 1;
            }
            f25C = n;
        }
    }
    if (!(f248 & 1) && f260 == 0 && body.vel.x < 0.1f && body.vel.y < 0.1f) {
        f260 = 1;
        if (!(f248 & 8) && floorZ <= pos.z && -10000.0f < floorZ) {
            if (f248 & 4)
                floorAdd(where, eRand(), 3.0f, 1, 0);
            else if (f248 & 2)
                floorAdd(where, eRand(), 6.0f, 1, 0);
            else
                floorAdd(where, eRand(), 0.0f, 1, 0);
        }
    }
    f24C = body.vel.z;
}
#endif

extern ParticleDef coneOfColdParticle1;
extern ParticleDef snowParticle1_007D5F70;
extern unsigned int eRandState;

// The global generator, which retail inlines here (the members above use GameObject's own seed).
static inline unsigned int eRand()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

// Cone of cold: sprays frost and snow particles along `angle`, and every 8th frame throws out an invisible damager.
// NONMATCHING draft, 123/405 aligned, size 0x528 vs 0x654: retail inlines the unit-sphere random into the loops with different scheduling, and builds the
// DummyDamager's fields inline after the Projectile constructor.
#ifdef NONMATCHING
void coneOfCold(Point3 pos, int angle, Creature *owner)
{
    Point3 at, vel, spawn, dir;
    float dx = icos(angle) * 61.32f;
    float dy = isin(angle) * 61.32f;
    for (int i = 0; i < 16; i++) {
        do {
            at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
        at.x *= 1.12f;
        at.y *= 1.12f;
        at.z *= 1.12f;
        at.x += pos.x;
        at.y += pos.y;
        at.z += pos.z;
        do {
            vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
        vel.x *= 12.129f;
        vel.z *= 12.129f;
        vel.y = vel.y * 12.129f + dy;
        vel.x += dx;
        P_AddParticle(&coneOfColdParticle1, &at, &vel, 0.0f);
    }
    for (int i = 0; i < 32; i++) {
        do {
            at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
        at.x *= 10.0f;
        at.y *= 10.0f;
        at.z *= 10.0f;
        at.x += pos.x;
        at.y += pos.y;
        at.z += pos.z;
        do {
            vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
        vel.x *= 12.129f;
        vel.z *= 12.129f;
        vel.x += dx * 0.5f;
        vel.y = vel.y * 12.129f + dy * 0.5f;
        P_AddParticle(&snowParticle1_007D5F70, &at, &vel, 0.0f);
    }
    dir.x = vel.x * 4.0f;
    dir.y = vel.y * 4.0f;
    dir.z = vel.z * 4.0f;
    if ((frameNm & 7) == 0)
        new DummyDamager(at, dir, 30, 4, 0x12, 5.0f, 0x80C040, owner, 1);
}
#endif

extern ParticleDef BurningHandsParticle1;
extern ParticleDef LineParticle1;

// Burning hands: three fans of fire particles that wobble around `angle`, a line of sparks straight ahead, and every 8th
// frame an invisible damager.
// NONMATCHING draft, 148/448 aligned, size 0x5b8 vs 0x700: retail inlines the unit-sphere random into the loops with different scheduling, and builds the
// DummyDamager's fields inline after the Projectile constructor.
#ifdef NONMATCHING
void burningHands(Point3 pos, int angle, Creature *owner)
{
    Point3 at, vel, spawn, dir;
    for (int n = 0; n < 3; n++) {
        int t = (frameNm << 11) + n * 0x4F14;
        float a = (float)(angle - 0x762 + n * 0x762);
        float dx = icos((int)(a + isin(t) * 678.0f)) * 61.32f;
        float dy = isin((int)(a + icos(t) * 678.0f)) * 61.32f;
        for (int i = 0; i < 5; i++) {
            do {
                at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
            at.x *= 1.12f;
            at.y *= 1.12f;
            at.z *= 1.12f;
            at.x += pos.x;
            at.y += pos.y;
            at.z += pos.z;
            do {
                vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
            vel.x *= 2.655f;
            vel.z *= 2.655f;
            vel.y = vel.y * 2.655f + dy;
            vel.x += dx;
            P_AddParticle(&BurningHandsParticle1, &at, &vel, 0.0f);
        }
    }
    float dx = icos(angle) * 61.32f;
    float dy = isin(angle) * 61.32f;
    for (int i = 0; i < 5; i++) {
        do {
            at.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            at.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
        at.x *= 1.12f;
        at.y *= 1.12f;
        at.z *= 1.12f;
        at.x += pos.x;
        at.y += pos.y;
        at.z += pos.z;
        do {
            vel.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            vel.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
        vel.x *= 20.689f;
        vel.z *= 20.689f;
        vel.x += dx;
        vel.y = vel.y * 20.689f + dy;
        P_AddParticle(&LineParticle1, &at, &vel, 0.0f);
    }
    dir.x = vel.x * 4.0f;
    dir.y = vel.y * 4.0f;
    dir.z = vel.z * 4.0f;
    if ((frameNm & 7) == 0)
        new DummyDamager(at, dir, 30, 4, 10, 1.067f, 0x80C040, owner, 1);
}
#endif

extern ParticleDef cFireParticle;
extern ParticleDef cSmokeParticle;

// Draft of a burning creature's flames: two passes over random points of its model's shadow, first fire (budget 16.59 per unit of
// `intensity`) then smoke (3.76 per unit); at each point it throws sparks for as long as the point's size (squared) lasts, each
// started at a random spot around the point and flung in a random direction (10 for fire, 9 for smoke) with a random particle parameter.
// NONMATCHING draft, 75/381 aligned, size 0x3f0 vs 0x5f4: written from the m2c output alone, so the first float and the last one
// (unused here) are guesses; retail has the sparks loop twice (once per pass) where this has it once.
#ifdef NONMATCHING
void fxRunCreatureFire(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                       float intensity, float drift, float f3)
{
    if (!gameCloseToCamera(&at))
        return;
    if (!model)
        return;
    int count = modelGetNmShadowPoints(model);
    if (!count)
        return;
    for (int pass = 0; pass < 2; pass++) {
        int budget = (int)(intensity * (pass == 0 ? 16.59358788f : 3.760937929f));
        for (; budget > 0; budget--) {
            Point3 p;
            float f;
            modelGetShadowPos(model, anim, at, heading, (int)eRandStep() % count, &p, &f, 0, intensity);
            Point3 push(icos(heading) * drift, isin(heading) * drift, 0.0f);
            p.x += push.x;
            p.y += push.y;
            p.z += push.z;
            for (float left = f * f; left > 0.0f; left -= 114511400.0f) {
                float s = f * 1.005969882f * 0.0001f;
                Point3 start;
                Point3 vel;
                start.x = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
                start.y = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
                start.z = ((int)eRandStep() * 0.0000152587890625f - 0.5f) * s;
                start.x += p.x;
                start.y += p.y;
                start.z += p.z;
                do {
                    vel.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                    vel.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                    vel.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                } while (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z > 1.0f);
                float k = pass == 0 ? 10.0f : 9.0f;
                vel.x *= k;
                vel.y *= k;
                vel.z *= k;
                P_AddParticle(pass == 0 ? &cFireParticle : &cSmokeParticle, &start, &vel, (int)eRandStep() * 0.0000152587890625f * 0.3f);
            }
        }
    }
}
#endif

extern ParticleDef ballSparkParticle_007D6330;
extern ParticleDef ballSmokeParticle_007D6380;
int P_StartLightning(Point3 from, Point3 to, int width, int depth, float amp, float jitter, unsigned int color);

// Draft of the shock effect on a creature: three lightning bolts between random points of its model's shadow (kept in the state as
// two point numbers and the bolt's id, 8 bytes each from state + 8). A bolt is re-rolled when it has none or 20000 in 65536 of the
// time, otherwise it follows its two points, and each end spits a spark (and every tenth time a puff of smoke).
// NONMATCHING draft, 158/451 aligned, size 0x64c vs 0x70c: written from the m2c output alone; the arguments of P_MoveLightning and the first float are guesses.
#ifdef NONMATCHING
void fxRunCreatureShock(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                        float scale, float drift, unsigned int color)
{
    struct Bolt {
        short p;
        short q;
        int id;
    } *bolts = (Bolt *)((char *)state + 8);
    if (!gameCloseToCamera(&at))
        return;
    if (!model)
        return;
    int count = modelGetNmShadowPoints(model);
    if (!count)
        return;
    for (int i = 0; i < 3; i++) {
        Bolt *b = &bolts[i];
        Point3 from, to;
        float f;
        if (b->id == 0 || eRandStep() < 20000) {
            b->id = 0;
            b->p = (int)eRandStep() % count;
            b->q = (int)eRandStep() % count;
            modelGetShadowPos(model, anim, at, heading, b->p, &from, &f, 0, scale);
            modelGetShadowPos(model, anim, at, heading, b->q, &to, &f, 0, scale);
            if (drift != 0.0f) {
                Point3 push(icos(heading) * drift, isin(heading) * drift, 0.0f);
                from.x += push.x;
                from.y += push.y;
                from.z += push.z;
                to.x += push.x;
                to.y += push.y;
                to.z += push.z;
            }
            b->id = P_StartLightning(from, to, 0xCF, 4, 7.779999733f, 4.46999979f, color);
        } else {
            if (b->p > count)
                b->p = 0;
            if (b->q > count)
                b->q = 0;
            modelGetShadowPos(model, anim, at, heading, b->p, &from, &f, 0, scale);
            modelGetShadowPos(model, anim, at, heading, b->q, &to, &f, 0, scale);
            if (drift != 0.0f) {
                Point3 push(icos(heading) * drift, isin(heading) * drift, 0.0f);
                from.x += push.x;
                from.y += push.y;
                from.z += push.z;
                to.x += push.x;
                to.y += push.y;
                to.z += push.z;
            }
            P_MoveLightning(b->id, from, to, 0xCF, 4);
            Point3 v;
            do {
                v.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                v.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                v.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            v.x *= 21.59999847f;
            v.y *= 21.59999847f;
            v.z = v.z * 21.59999847f + 1.632999897f;
            P_AddParticle(&ballSparkParticle_007D6330, &from, &v, 0.0f);
            if (eRandStep() % 10 == 0) {
                v.x *= 0.25f;
                v.y *= 0.25f;
                v.z *= 0.25f;
                P_AddParticle(&ballSmokeParticle_007D6380, &from, &v, 0.0f);
            }
            do {
                v.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                v.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                v.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            v.x *= 21.59999847f;
            v.y *= 21.59999847f;
            v.z = v.z * 21.59999847f + 1.632999897f;
            P_AddParticle(&ballSparkParticle_007D6330, &to, &v, 0.0f);
            if (eRandStep() % 10 == 0) {
                v.x *= 0.25f;
                v.y *= 0.25f;
                v.z *= 0.25f;
                P_AddParticle(&ballSmokeParticle_007D6380, &to, &v, 0.0f);
            }
        }
    }
}
#endif

extern ParticleDef ballParticle_007D6010;
extern ParticleDef trailParticle_007D6060;

// Draft of an explosion of `scale` (1 = a fireball): a burst of 44 ball particles flung from a sphere of 9.8 * scale around it,
// then scale * 16 sparks that fly out (1.89 * scale), fall (0.02 per frame, in double arithmetic) and leave a trail particle each
// frame for 40 frames, all within this one call.
// NONMATCHING draft, 119/369 aligned, size 0x598 vs 0x5e0: retail's frame, the double arithmetic and the unit-sphere loops are scheduled differently, and the
// 120-spark limit of its frame is a guess from the stack size.
#ifdef NONMATCHING
void makeExplosion(Point3 pos, float scale)
{
    struct Spark {
        Point3 pos;
        Point3 vel;
    } sparks[120];
    int n = (int)(scale * 0.5f * 32.0f);
    Point3 at, vel, dir;
    for (int i = 0; i < 44; i++) {
        do {
            at.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            at.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            at.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
        at.x *= scale * 9.799999237f;
        at.y *= scale * 9.799999237f;
        at.z *= scale * 9.799999237f;
        dir = at;
        float inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        vel.x = dir.x * inv * (scale * 2.059999943f);
        vel.y = dir.y * inv * (scale * 2.059999943f);
        vel.z = dir.z * inv * (scale * 2.059999943f);
        at.x += pos.x;
        at.y += pos.y;
        at.z += pos.z;
        P_AddParticle(&ballParticle_007D6010, &at, &vel, (int)eRandStep() * 0.0000152587890625f * 0.1899999976f);
    }
    for (int i = 0; i < n; i++) {
        do {
            at.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            at.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            at.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
        sparks[i].vel.x = at.x * (scale * 1.889999986f);
        sparks[i].vel.y = at.y * (scale * 1.889999986f);
        sparks[i].vel.z = at.z * (scale * 1.889999986f);
        sparks[i].pos = pos;
    }
    for (int frame = 0; frame < 40; frame++) {
        for (int i = 0; i < n; i++) {
            sparks[i].pos.x += sparks[i].vel.x;
            sparks[i].pos.y += sparks[i].vel.y;
            sparks[i].pos.z += sparks[i].vel.z;
            sparks[i].vel.z = (float)((double)sparks[i].vel.z - 0.02);
            do {
                at.x = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                at.y = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
                at.z = (int)eRandStep() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (at.x * at.x + at.y * at.y + at.z * at.z > 1.0f);
            at.x *= scale * 1.539999962f;
            at.y *= scale * 1.539999962f;
            at.z *= scale * 1.539999962f;
            P_AddParticle(&trailParticle_007D6060, &sparks[i].pos, &at, (float)frame * 0.02499999851f);
        }
    }
}
#endif

struct ShooterPlayerSlot {
    char pad0000[0x5570];
    GameObject *creature;       // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern ShooterPlayerSlot player[];

// Draft of the wall shooter: it runs every frame while a player is within 720 units, else on the medium list. Every `f54` frames
// (or while one of its four arrow counters runs) it looks along each of the four directions (a 192 wide, 720 long box) for
// something with bit 0x40 set and a clear line to it; kind 0 sprays sparks, kind 1 (when that direction's counter is a
// multiple of 8) shoots a random arrow with its swish sound, and counts the counter down.
// NONMATCHING draft, 265/449 aligned, size 0x6e8 vs 0x710: written from the m2c output alone; the arguments of worldHitscan and of the arrow's MissileWeapon are guesses.
#ifdef NONMATCHING
void Shooter::msg_run()
{
    char near = 0;
    for (int i = 0; i < nmPlayers; i++) {
        GameObject *p = player[i].creature;
        if (p) {
            float dx = pos.x - p->pos.x;
            float dy = pos.y - p->pos.y;
            float dz = pos.z - p->pos.z;
            if (dx * dx + dy * dy + dz * dz < 518400.0f)
                near = 1;
        }
    }
    if (near != f4C) {
        if (near)
            objectAddToRunList(this);
        else
            objectAddToMediumRunList(this);
    }
    f4C = near;
    if (f52 == 1) {
        if (frameNm % (short)f54 == 0) {
            for (int i = 0; i < 4; i++) {
                if (f4D[i] == 0)
                    f4D[i] = 40;
            }
        }
    }
    if (frameNm % f54 == 0 || f4D[0] + f4D[1] + f4D[2] + f4D[3] != 0) {
        for (int dir = 0; dir < 4; dir++) {
            Point3 ray(0.0f, 0.0f, 0.0f);
            Point3 lo(pos.x, pos.y, pos.z - 60.0f);
            Point3 hi(pos.x, pos.y, pos.z + 60.0f);
            switch (dir) {
            case 0:
                heading = 0;
                ray.x = 1.0f;
                hi.x = pos.x + 720.0f;
                lo.y = pos.y - 96.0f;
                hi.y = pos.y + 96.0f;
                break;
            case 1:
                heading = -0x4000;
                ray.y = -1.0f;
                lo.x = pos.x - 96.0f;
                hi.x = pos.x + 96.0f;
                lo.y = pos.y - 720.0f;
                break;
            case 2:
                heading = -0x8000;
                ray.x = -1.0f;
                lo.x = pos.x - 720.0f;
                lo.y = pos.y - 96.0f;
                hi.y = pos.y + 96.0f;
                break;
            default:
                heading = 0x4000;
                ray.y = 1.0f;
                lo.x = pos.x - 96.0f;
                hi.x = pos.x + 96.0f;
                hi.y = pos.y + 720.0f;
                break;
            }
            GameObject *found[256];
            objectFindInBox(lo, hi, found, 0x100);
            for (int i = 0; found[i]; i++) {
                if (!(found[i]->flags & 0x40))
                    continue;
                Point3 from(pos.x + icos(heading) * 36.0f, pos.y + isin(heading) * 36.0f, pos.z);
                if (worldHitscan(world, from, ray, 48.0f, 0) != -1.0f)
                    continue;
                if (f52 == 0) {
                    Point3 vel(icos(heading) * 240.0f, isin(heading) * 240.0f, 0.0f);
                    Point3 at(pos.x + icos(heading) * 34.0f, pos.y + isin(heading) * 34.0f, pos.z);
                    int n = (levelFlags & 0x8000) ? 60 : 25;
                    new (blockAlloc(sizeof(Sparks))) Sparks(at, vel, 0, 0, 0, n, 12, 0, 80);
                } else if (f52 == 1) {
                    if (f4D[dir] != 0) {
                        if ((f4D[dir] & 7) == 0) {
                            int ang = heading + eRand() % 1000 - 500;
                            float dx = icos(ang) * 4.0f;
                            float dy = isin(ang) * 4.0f;
                            int up = eRand() % 60 - 30;
                            Point3 vel(dx * 100.0f, dy * 100.0f, (float)up);
                            Point3 at(pos.x + icos(heading) * 22.0f, pos.y + isin(heading) * 22.0f, pos.z);
                            char name[0x50];
                            sprintf(name, D_0046CFD0, eRand() % 5 + 1);
                            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00485098, name), this, 1.0f);
                            int a = 1;
                            int b = 6;
                            if (levelFlags & 0x8000) {
                                a = 10;
                                b = 34;
                            }
                            new (blockAlloc(sizeof(MissileWeapon))) MissileWeapon(0, (_modelHeader *)item::globalItem[0].resource0,
                                                                                  (_texture *)item::globalItem[0].resource1, at, vel,
                                                                                  ang - 0x4000, 0, 0, 0, a, b, 0, 0, 10, 4, 0);
                        }
                        if (f4D[dir] != 0)
                            f4D[dir]--;
                    }
                }
            }
        }
    }
}
#endif
