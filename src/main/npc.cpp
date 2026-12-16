// Unit main/NPC.
#include "gameobject.h"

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

// Rondo: the trigger wakes it up in state 2 with its second chunk set showing.
void Rondo::msg_trigger(int id)
{
    if (id == 0) {
        chunkSet = 2;
        activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 2);
        f3C4 = 1;
    }
}
