// Unit main/NPC.
#include "gameobject.h"
#include "net.h"
#include "world.h"
#include "netlobby.h"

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

#ifdef NONMATCHING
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
