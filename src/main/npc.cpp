// Unit main/NPC.
#include "gameobject.h"
#include "net.h"
#include "world.h"
#include "netlobby.h"

void objectAddToSlowRunList(GameObject *o);
extern "C" char *strcpy(char *, const char *);
void *lumpFindResource(char *lump, char *name);
void animRandomizeTime(AnimationState *a);
extern char playedStinger;
extern char D_00472040[];   // "showName"

NPC::NPC(Point3 pos, short heading, char *name, char *model, char *tex, char *idle, int v, float speed, char **tags)
    : Creature(pos, heading, 0, 8.0f, tags)
{
    char *self = (char *)this;
    turnSpeed = 0.7f;
    strcpy(self + 0x3C0, name);
    strcpy(self + 0x3E0, model);
    strcpy(self + 0x400, tex);
    *(short *)(self + 0x42A) = v;
    flags |= 0x1000008;
    for (int i = 4; i >= 0; i--)
        f58[i] = 1.0f;
    c28 = 0x24;
    radius = 20.0f;
    active = 0;
    *(void **)(self + 0x420) = lumpFindResource(self + 0x3C0, self + 0x3E0);
    *(void **)(self + 0x424) = lumpFindResource(self + 0x3C0, self + 0x400);
    state = 0;
    flags |= 0x100000;
    turnSpeed = 0.5f;
    moveSpeed = speed;
    *(int *)(self + 0x470) = 0;
    animInitState(&animation);
    if (lumpFindResource(self + 0x3C0, idle)) {
        animAdd(&animation, (AnimationHeader *)lumpFindResource(self + 0x3C0, idle), 1);
        animRandomizeTime(&animation);
    }
    activeChunks = modelGetActiveChunks(*(_modelHeader **)(self + 0x420), 0);
    objectAddToSlowRunList(this);
    if (!findTagString(D_00472040, 0))
        flags &= ~0x100000;
    playedStinger = 0;
    finishConstruction();
}

extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int strcmp(const char *, const char *);
void *objectFindAnimation(GameObject *o, char *name);
void objectAddToRunList(GameObject *o);
extern char D_004857E8[];   // "name"
extern int D_004857F0[];    // "npc"
extern char D_00472050[];   // "lumpname"
extern char D_004857F8[];   // "%s.lmp"
extern char D_00485800[];   // "npc.lmp"
extern char D_00485808[];   // "wakname"
extern char D_00485810[];   // "%s.vif"
extern char D_00485818[];   // "rawname"
extern char D_00485820[];   // "%s.tex"
extern char D_00485828[];   // "idle"
extern char D_00472060[];   // "change%d"

#ifdef NONMATCHING // the declaration `NPC(Point3, short, char **);` in class NPC is also gated: declaring it shifts Player::msg_hurt codegen
// 192/224 aligned, 0x378 vs 0x380: the logic is right; retail keeps the lump pointer in s2 (ours s3), the tag-name constants in
// s1 and the model/texture pointers in s1 too, and has a nop before the `change%d` loop that ours lacks.
// Placed from the level: the lump, model, texture and name come from the object's tags (a "npc.lmp" lump means none given).
NPC::NPC(Point3 pos, short heading, char **tags) : Creature(pos, heading, 0, 8.0f, tags)
{
    char *self = (char *)this;
    flags |= 0x1000008;
    flags |= 0x100000;
    c28 = 0x24;
    radius = 20.0f;
    turnSpeed = 0.5f;
    moveSpeed = 60.0f;
    state = 0;
    *(int *)(self + 0x470) = 0;
    if (!findTagString(D_004857E8, 0))
        *(int *)(lumpName + 0x6C) = D_004857F0[0];
    else
        strcpy(lumpName + 0x6C, findTagString(D_004857E8, 0));
    if (findTagString(D_00472050, 0))
        sprintf(lumpName, D_004857F8, findTagString(D_00472050, 0));
    else
        sprintf(lumpName, D_004857F8, lumpName + 0x6C);
    if (!strcmp(lumpName, D_00485800)) {
        objectAddToDeleteList(this);
        return;
    }
    char *model = self + 0x3E0;
    if (findTagString(D_00485808, 0))
        sprintf(model, D_00485810, findTagString(D_00485808, 0));
    else
        sprintf(model, D_00485810, lumpName + 0x6C);
    *(void **)(self + 0x420) = lumpFindResource(lumpName, model);
    char *tex = self + 0x400;
    if (findTagString(D_00485818, 0))
        sprintf(tex, D_00485820, findTagString(D_00485818, 0));
    else
        sprintf(tex, D_00485820, lumpName + 0x6C);
    *(void **)(self + 0x424) = lumpFindResource(lumpName, tex);
    AnimationState *a = &animation;
    animInitState(a);
    AnimationHeader *idle = (AnimationHeader *)objectFindAnimation(this, D_00485828);
    if (idle) {
        animAdd(a, idle, 1);
        animRandomizeTime(a);
    }
    chunkSet = 0;
    for (int i = 0; i < 32; i++) {
        char buf[16];
        sprintf(buf, D_00472060, i);
        if (findTagString(buf, 0))
            chunkSet |= 1 << i;
    }
    activeChunks = modelGetActiveChunks(*(_modelHeader **)(self + 0x420), chunkSet);
    objectAddToRunList(this);
    active = 1;
    if (!findTagString(D_00472040, 0))
        flags &= ~0x100000;
    finishConstruction();
}
#endif

// Saves the NPC: its lump name, two more names from its record, a short at 0x42A, the chunk set and the speed.
int NPC::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = objectSaveAddToStringPool(lumpName);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)this + 0x3E0);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)this + 0x400);
    buf += 4;
    *(int *)buf = *(short *)((char *)this + 0x42A);
    buf += 4;
    *(int *)buf = chunkSet;
    buf += 4;
    *(float *)buf = moveSpeed;
    buf += 4;
    return buf - start;
}

extern "C" char *strcpy(char *, const char *);
extern char playedStinger;
void *lumpFindResource(char *lump, char *name);
void *objectFindAnimation(GameObject *o, char *name);
void animRandomizeTime(AnimationState *a);
extern char D_00485828[];   // "idle"

// Reads back what msg_save wrote, then loads the model and texture it names and starts the idle animation.
int NPC::msg_load(char *buf)
{
    char *start = buf;
    char *self = (char *)this;
    AnimationState *a = (AnimationState *)(self + 0x120);
    char *n0 = self + 0x3C0;
    char *n1 = self + 0x3E0;
    char *n2 = self + 0x400;
    buf += 4;
    strcpy(n0, objectSaveGetFromStringPool(*(int *)(buf - 4)));
    buf += 4;
    strcpy(n1, objectSaveGetFromStringPool(*(int *)(buf - 4)));
    buf += 4;
    strcpy(n2, objectSaveGetFromStringPool(*(int *)(buf - 4)));
    buf += 4;
    int shortVal = *(int *)(buf - 4);
    buf += 4;
    int set = *(int *)(buf - 4);
    buf += 4;
    float speed = *(float *)(buf - 4);
    *(short *)(self + 0x42A) = shortVal;
    moveSpeed = speed;
    chunkSet = set;
    *(void **)(self + 0x420) = lumpFindResource(n0, n1);
    *(void **)(self + 0x424) = lumpFindResource(n0, n2);
    animInitState(a);
    AnimationHeader *idle = (AnimationHeader *)objectFindAnimation(this, D_00485828);
    if (idle) {
        animAdd(a, idle, 1);
        animRandomizeTime(a);
    }
    activeChunks = modelGetActiveChunks(*(_modelHeader **)(self + 0x420), chunkSet);
    playedStinger = 0;
    return buf - start;
}

extern "C" int strcasecmp(const char *, const char *);
extern char cutMode;
extern char levelName[];
extern char D_00485858[];   // "sylea"
extern char D_00485838[];   // "firlow"
extern char D_00485860[];   // "hate3"
extern char D_00472128[];   // "idle1.anm"

// The cut-scene NPCs react to triggers: sylea toggles her second chunk set, firlow on hate3 plays his idle1 animation.
void NPC::msg_trigger(int id)
{
    char *self = (char *)this;
    if (cutMode && !strcasecmp(self + 0x42C, D_00485858)) {
        if (id)
            chunkSet = 2;
        else
            chunkSet = 0;
        activeChunks = modelGetActiveChunks(*(_modelHeader **)(self + 0x420), chunkSet);
    } else if (!strcasecmp(self + 0x42C, D_00485838) && !strcasecmp(levelName + 0x51, D_00485860)) {
        *(int *)(self + 0x470) = 1;
        animAddTransitionTo((AnimationState *)(self + 0x120), (AnimationHeader *)lumpFindResource(self + 0x3C0, D_00472128), 0.1f, 3);
    } else {
        Creature::msg_trigger(id);
    }
}

#ifdef NONMATCHING
extern char D_00472138[];   // "walk.anm"
void animGlobalSync(AnimationState *a);

// 62/88 aligned, 0x160 vs 0x158: retail tests newState == 1, then < 2, then == 0 (ours tests 0 first) and keeps `this` in s2
// and newState in s1; it also has two separate 0.1f pool entries (D_004819D0/D4) where ours merges them. Permuter found nothing.
// 0 idle (firlow after his trigger uses idle1), 1 wander: pick a destination and walk there.
void NPC::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    int s = newState;
    switch (s) {
    case 0: {
        AnimationHeader *h = 0;
        if (*(int *)((char *)this + 0x470) && !strcasecmp((char *)this + 0x42C, D_00485838))
            h = (AnimationHeader *)lumpFindResource((char *)this + 0x3C0, D_00472128);
        if (!h)
            h = (AnimationHeader *)objectFindAnimation(this, D_00485828);
        if (h)
            animAddTransitionTo(&animation, h, 0.1f, 3);
        break;
    }
    case 1:
        wanderTarget = getSmartRandomDestination(200);
        if (state != s) {
            animAddTransitionTo(&animation, (AnimationHeader *)lumpFindResource((char *)this + 0x3C0, D_00472138), 0.1f, 0x803);
            animGlobalSync(&animation);
        }
        break;
    }
    state = newState;
}

extern char D_00485848[];   // NPC name whose glow is recoloured
extern char D_00485850[];   // level it keeps its default glow in
extern char D_004720B8[];   // lump name that spawns the king's sparkle
extern ParticleDef kingParticle;
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);

// Draft, 146/319 aligned, size 0x4fc vs 0x4bc: the vehicle's pos/rot update call (vtable slot 0x90 on the driven
// vehicle, args &pos and &rot) is only approximated, and the wander branch's double compares are written by guess.
// Each frame: recolour the glow of one named NPC, update from the vehicle it drives or wander/idle by state, and the lump
// that owns the king particle spits sparkles from its attachment point one frame in four.
void NPC::msg_run()
{
    char *self = (char *)this;
    everyFrame(*(_modelHeader **)(self + 0x420));
    if (!strcasecmp(self + 0x42C, D_00485848) && strcasecmp(levelName + 0x51, D_00485850)) {
        glow.g = 0x32;
        glow.b = 0x9A;
        glow.a = 0x53;
        glow.r = 0x32;
    }
    if (!*(int *)(self + 0x46C) && !objectActivationCheck(600))
        return;
    creatureAdvanceAnimation(1.0f);
    if (*(int *)(self + 0x46C)) {
        objectUpdateInGrid(this);
    } else {
        switch (state) {
        case 0:
            if (flags64 & 0x8000000)
                setState(1);
            break;
        case 1: {
            int saved = (int)moveSpeed;
            double d = vel.x;
            if (d < 0.0)
                d = -d;
            if (d > 0.5) {
                moveSpeed = 0.0f;
            } else {
                d = vel.y;
                if (d < 0.0)
                    d = -d;
                if (d > 0.5)
                    moveSpeed = 0.0f;
            }
            smartWander();
            moveSpeed = saved;
            break;
        }
        }
    }
    if (!strcmp(self + 0x3C0, D_004720B8)) {
        Point3 held;
        Point3 dir;
        modelGetCharAttachmentPos(*(_modelHeader **)(self + 0x420), pos, heading, &animation, 0, &held, &dir, speedScale);
        if (!(eRand() & 3)) {
            Point3 a;
            do {
                a.x = (float)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                a.y = (float)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                a.z = (float)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (a.x * a.x + a.y * a.y + a.z * a.z > 1.0f);
            Point3 unused;
            unused.x = a.x * 12.0f + dir.x;
            unused.y = a.y * 12.0f + dir.y;
            unused.z = a.z * 12.0f + dir.z;
            Point3 b;
            do {
                b.x = (float)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                b.y = (float)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                b.z = (float)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (b.x * b.x + b.y * b.y + b.z * b.z > 1.0f);
            held.x += b.x;
            held.y += b.y;
            held.z += b.z;
            P_AddParticle(&kingParticle, &held, &dir, 0.0f);
        }
    }
}

int playerSelectionRunning();
int playerSelectionNPCVisible(NPC *n);
int playerSelectionGetNPCActiveChunks(NPC *n);
void playerSelectionNPCDraw(NPC *n, _modelHeader *m, _drawRecord *rec);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int c);
extern "C" char *strstr(const char *, const char *);
extern char D_00485830[];   // "%s" style format for the far-away model/texture names
extern char D_00485840[];   // "selection" lump tag
extern char D_00472070[];   // "exclamation"
extern char D_00472080[];   // "exclamationShort"
extern char D_00472098[];   // "icons.lmp"
extern char D_004720A8[];   // "exclaim.tex"
extern char D_004720C8[], D_004720D8[], D_004720E8[], D_004720F8[], D_00472108[], D_00472118[];

// Draft, 255/392 aligned, size 0x5fc vs 0x630: skipped when it is behind the camera, loads the model/texture of the far-away version when it is far
// (or not a placed NPC), draws an exclamation mark over its head while its script says so, then the extras of a few special lumps.
void NPC::msg_draw()
{
    char *self = (char *)this;
    Point3 d;
    d.x = pos.x - worldCameraPos.x;
    d.y = pos.y - worldCameraPos.y;
    d.z = pos.z - worldCameraPos.z;
    Point3 col;
    col.x = worldViewMatrix.m[2];
    col.y = worldViewMatrix.m[6];
    col.z = worldViewMatrix.m[10];
    _modelHeader *model = *(_modelHeader **)(self + 0x420);
    _texture *tex = *(_texture **)(self + 0x424);
    if (d.x * col.x + d.y * col.y + d.z * col.z > 0.0f)
        return;
    if (playerSelectionRunning() && !playerSelectionNPCVisible(this))
        return;
    float range = cutMode ? 300.0f : 240.0f;
    char *lump = self + 0x3C0;
    char buf[0x50];
    float dx = pos.x - worldCameraPos.x;
    float dy = pos.y - worldCameraPos.y;
    float dz = pos.z - worldCameraPos.z;
    if (range < dx * dx + dy * dy + dz * dz) {
        if (*(short *)(self + 0x42A) < 0) {
            sprintf(buf, D_00485830, self + 0x3E0);
            model = (_modelHeader *)lumpFindResource(lump, buf);
            sprintf(buf, D_00485830, self + 0x400);
            tex = (_texture *)lumpFindResource(lump, buf);
            activeChunks = modelGetActiveChunks(model, chunkSet);
        }
        if (gameCam && gameCam->f34 == 1) {
            if (findTagString(D_00472070, 0)) {
                if (scriptStart(findTagString(D_00472070, 0)) == 1) {
                    Point3 p(pos.x, pos.y, pos.z + 72.0f);
                    if (findTagString(D_00472080, 0))
                        p.z = pos.z + 48.0f;
                    Point3 q;
                    float w = matTransform(&q, &worldViewMatrix, &p);
                    float inv = 1.0f / w;
                    q.x *= inv;
                    q.y *= inv;
                    q.z *= inv;
                    _texture *icon = (_texture *)lumpFindResource(D_00472098, D_004720A8);
                    int y = (int)q.y;
                    int x = (int)(q.x * 0.5f);
                    textureDrawColor(icon, x + 0x125, y + 0xA6, 5, ((int)(isin(frameNm << 10) * 16.0f + 112.0f) << 24) | 0x808080);
                }
            }
        }
    } else {
        activeChunks = modelGetActiveChunks(*(_modelHeader **)(self + 0x420), chunkSet);
    }
    if (!cutMode && !strcasecmp(self + 0x42C, D_00485838)) {
        sprintf(buf, D_00485830, self + 0x3E0);
        model = (_modelHeader *)lumpFindResource(lump, buf);
        sprintf(buf, D_00485830, self + 0x400);
        tex = (_texture *)lumpFindResource(lump, buf);
        activeChunks = modelGetActiveChunks(model, chunkSet);
    }
    if (strstr(lump, D_00485840))
        activeChunks = playerSelectionGetNPCActiveChunks(this);
    _drawRecord *rec = draw(model, tex, 0);
    if (!strcmp(lump, D_004720B8)) {
        int n = (int)(ef1Noise((int)this * 0x19660D + (frameNm << 4) + 0x7EFE41) * 500.0f);
        Point3 at = pos;
        Point3 held;
        Point3 dir;
        modelGetCharAttachmentPos(model, at, heading, &animation, 0, &held, &dir, speedScale);
        P_FaceSprite(held, 5.0f, (float)(n + 4000), 0x54, 0x65, 0x2E, 0x5E, haloTexture2, 0, 2);
    }
    if (strstr(lump, D_00485840))
        playerSelectionNPCDraw(this, model, rec);
    if (!strcmp(lump, D_004720C8)) {
        sprintf(buf, D_004720D8);
        _modelHeader *m = (_modelHeader *)lumpFindResource(lump, buf);
        sprintf(buf, D_004720E8);
        _texture *t = (_texture *)lumpFindResource(lump, buf);
        modelDrawAttachment(m, t, 0, model, rec, -1, -1, 0);
    }
    if (!strcmp(lump, D_004720F8)) {
        sprintf(buf, D_00472108);
        _modelHeader *m = (_modelHeader *)lumpFindResource(lump, buf);
        sprintf(buf, D_00472118);
        _texture *t = (_texture *)lumpFindResource(lump, buf);
        modelDrawAttachment(m, t, 0, model, rec, -1, -1, 0);
    }
}
#endif

void animGlobalSync(AnimationState *a);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
extern GameObject::resourceMap rondoResourceMap[];
void objectAddToRunList(GameObject *o);

Rondo::Rondo(Point3 pos, short heading, char **tags) : Creature(pos, heading, rondoResourceMap, 10.0f, tags)
{
    int fl = flags | 0x1000000;
    long long f6 = flags64 | 0x400040000LL;
    turnSpeed = 1.2f;
    radius = 20.0f;
    createdFrame = frameNm;
    flags = fl;
    flags64 = f6;
    charmTimer = -1;
    f3C0 = 0;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f100 = 0;
    f3C4 = 0;
    setParameters(1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[5].anim, 1);
    chunkSet = 1;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 1);
    active = 1;
    objectAddToRunList(this);
    setAnimEventFlags(3, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

// Rondo's states: 0 idle (waits a while, then 5 when triggered), 1 wander, 5/9 triggered idle, 6/8 one-shot gestures,
// 7 look at an enemy in the zone, 10 run vfnC0 and idle.
void Rondo::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        *(int *)((char *)this + 0x100) = stunStart + eRand() % 120 + 120;
        if (f3C4)
            goto triggered;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        *(int *)((char *)this + 0x100) = stunStart + eRand() % 120 + 300;
        if (flags64 & 0xC00000)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[9].anim, 0.1f, 0x803);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 7: {
        GameObject *e = alternateEnemyInZone(0.0f, 100.0f, heading, 0x7FFF);
        if (e) {
            listDestroy((ListHead *)((char *)this + 0x3C0));
            listOnewayLink((ListHead *)((char *)this + 0x3C0), (ListHead *)e, e);
            animAddTransitionTo(&animation, (AnimationHeader *)resources[9].anim, 0.1f, 0x803);
            *(int *)((char *)this + 0x100) = stunStart + 120;
        } else {
            newState = state;
        }
        break;
    }
    case 6:
        animAddOneShot(&animation, (AnimationHeader *)resources[3].anim, 0.1f, 0.1f, 8);
        break;
    case 8:
        if (state == 9) {
            newState = state;
        } else {
            animAddOneShot(&animation, (AnimationHeader *)resources[4].anim, 0.1f, 0.1f, 0x10);
        }
        break;
    case 5:
    case 9:
    triggered:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 3);
        break;
    case 10:
        vfnC0();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 6);
        break;
    default:
        state = 0;
        break;
    }
    state = newState;
}

#if 0   // draft: build with NONMATCHING and `void msg_run();` declared in Rondo (that declaration shifts Cyclops::Cyclops)
// 174/180 aligned, 0x2c0 vs 0x2d0: same miss as the Gnome drafts: retail keeps each `setState(n)` tail of the switch separate
// (the f100 < stunStart test of state 7 is not shared with state 1's), ours cross-jumps them.
// Each frame: state 0 goes wandering (1) when it is far from home or has idled long enough, 1 walks to its target and then
// back to 0, 7 flees a linked enemy until its timer is over, 6 swings at its enemy, and 10 (dying) leaves the run list.
void Rondo::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    int adv = creatureAdvanceAnimation(1.0f);
    slideBack(0.3f);
    vfn19b();
    switch (state) {
    case 0:
        if (bFarFromHome())
            setState(1);
        else if (alternateEnemyInZone(0.0f, 20.0f, heading, 0x7FFF))
            setState(6);
        else if ((int)f100 < stunStart)
            setState(1);
        break;
    case 1:
        if (alternateEnemyInZone(0.0f, 20.0f, heading, 0x7FFF))
            setState(6);
        else if (steerAndRouteToPosition(wanderTarget))
            setState(0);
        else if ((int)f100 < stunStart)
            setState(0);
        break;
    case 7:
        if ((int)f100 >= stunStart && f3C0)
            flee2(*(GameObject **)(f3C0 + 0xC));
        else
            setState(0);
        break;
    case 5:
        if (bExitStatePersueIdle())
            setState(0);
        break;
    case 6:
        if (enemies.first) {
            if (adv & 1)
                produceMeleeDamage(36.0f, statA, statB, statC, 1, 0);
            turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            setState(0);
        break;
    case 8:
        if (!(animation.status & 0x10))
            setState(0);
        break;
    case 9:
        if (stunEnd < stunStart)
            setState(0);
        break;
    case 10:
        if (animation.status & 0x80)
            objectRemoveFromRunList(this);
        break;
    default:
        setState(0);
        break;
    }
}
#endif

#if 0   // draft: build with NONMATCHING and `void msg_draw();` declared in Rondo
// 105/116 aligned, 0x1d8 vs 0x1c8: same miss as Gnome::msg_draw: retail tests the camera with xori and loads the 1 only after
// scriptStart; we keep the f34 value in s2 and reuse it as the constant. Permuter found nothing in 15000 iterations.
// Needs `void msg_draw();` declared in Rondo; declaring it (with msg_run/setState) shifts Cyclops::Cyclops, so it is left out.
extern char D_00472070[];   // "exclamation"
extern char D_00472080[];   // "exclamationShort"
extern char D_00472098[];   // "icons.lmp"
extern char D_004720A8[];   // "exclaim.tex"

// Draws Rondo, then a bobbing exclamation mark over his head while his script says so (as in Gnome::msg_draw).
void Rondo::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (!gameCam)
        return;
    if (gameCam->f34 == 1) {
        if (findTagString(D_00472070, 0)) {
            if (scriptStart(findTagString(D_00472070, 0)) == 1) {
                Point3 p(pos.x, pos.y, pos.z + 72.0f);
                if (findTagString(D_00472080, 0))
                    p.z = pos.z + 48.0f;
                Point3 q;
                Point3 *pq = &q;
                float w = matTransform(pq, &worldViewMatrix, &p);
                float inv = 1.0f / w;
                pq->x *= inv;
                pq->y *= inv;
                pq->z *= inv;
                _texture *tex = (_texture *)lumpFindResource(D_00472098, D_004720A8);
                int y = (int)q.y;
                int x = (int)(q.x * 0.5f);
                textureDrawColor(tex, x + 0x125, y + 0xA6, 5, ((int)(isin(frameNm << 10) * 16.0f + 112.0f) << 24) | 0x808080);
            }
        }
    }
}
#endif

// Rondo: the trigger wakes it up in state 2 with its second chunk set showing.
void Rondo::msg_trigger(int id)
{
    if (id == 0) {
        chunkSet = 2;
        activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 2);
        f3C4 = 1;
    }
}
