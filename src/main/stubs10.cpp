// Small engine/model/texture/net helpers (4-12 instructions).
class GameObject;
struct Point3 {
    float x, y, z;
};
struct __listNode;

struct _modelHeader {
    char pad000[0x12];
    signed char b12;            // 0x12
    char pad013[0x24 - 0x13];
    unsigned char b24;          // 0x24
    unsigned char b25;          // 0x25
    signed char b26;            // 0x26
};

struct _texture {
    char pad000[0x1A];
    short cacheIndex;           // 0x1A
};

struct TexCacheEntry {
    char pad000[8];
    unsigned short refs;        // 0x8
    char pad00A[2];
};

struct DoorEntry {
    char pad000[6];
    unsigned short flags;       // 0x6
    char pad008[0x1C - 8];
};

struct _worldHeader {
    char pad000[0x54];
    DoorEntry *doors;           // 0x54
};

struct AlwaysPage {
    int page;
    int loaded;
};

extern int invMsgHandle;
extern int engineDisable30fps;
extern int compositeAlpha;
extern int fullFrameMode;
extern int engineFullFrameMode;
extern int trippleBufferMode;
extern void *uncompCacheAlloc;
extern void *uncompCacheBuffer;
extern TexCacheEntry cache_006E5D80[];
extern signed char padIndexMap[4];
extern _worldHeader *world;
extern AlwaysPage alwaysLoadedPage[];
extern int nmAlwaysPages;
extern int vblankHID;
extern int nmTasks;
extern const float D_00480554;
extern const float D_00480558;
extern const float D_0048055C;

typedef GameObject *(*CreateByNameFn)(char *, Point3, short, char **);
void objectSetCreateByNameFunction(CreateByNameFn fn);
void objectSetFilterFunction(int (*fn)(char *));
GameObject *createByName(char *name, Point3 pos, short a, char **b);
int neverSaveAlwaysLoadFromLump(char *name);

int netSendMessage(int handle, unsigned char *buf, int len);
void memFree(void *p);
void worldRunWater(_worldHeader *w);
void listRemove(__listNode *n);
void drawRemoveInterrupts();
extern "C" int DisableIntc(int n);
extern "C" int RemoveIntcHandler(int n, int id);

class GameObject {
public:
    char pad000[4];
    __listNode *runNode;        // 0x4
};

void gameobjInit()
{
    objectSetCreateByNameFunction(createByName);
    objectSetFilterFunction(neverSaveAlwaysLoadFromLump);
}

struct ModelCollision {
    int f[6];
};

ModelCollision *modelGetCollision(_modelHeader *h, int i)
{
    if (h->b25 == 0)
        return 0;
    return (ModelCollision *)((char *)h + (h->b25 << 4)) + i;
}

#ifdef NONMATCHING
// register allocation / operand order of the final adds differs (4/12 identical)
signed char modelGetPrimaryBone(_modelHeader *h, int i)
{
    return ((signed char *)h)[0x2E + i * 10 + (h->b12 * 4 + 4) * h->b26];
}
#endif

void msgResetPlayerAnimations(int a, int b)
{
    unsigned char buf[0x190];
    buf[0] = 5;
    buf[1] = a;
    buf[2] = b;
    netSendMessage(invMsgHandle, buf, 3);
}

void msgLevelUp(int a, int b)
{
    unsigned char buf[0x190];
    buf[0] = 9;
    buf[1] = a;
    buf[2] = b;
    netSendMessage(invMsgHandle, buf, 3);
}

void msgInventoryAdjustAbility(int a, int b)
{
    unsigned char buf[0x190];
    buf[0] = 6;
    buf[1] = a;
    *(short *)(buf + 2) = b;
    netSendMessage(invMsgHandle, buf, 4);
}

void engineSetVideoMode(bool b)
{
    if (!engineDisable30fps && compositeAlpha >= 0x80 && fullFrameMode != b) {
        engineFullFrameMode = b;
        fullFrameMode = b;
        trippleBufferMode = b ^ 1;
    }
}

void textureFreeCacheBuffer()
{
    if (uncompCacheAlloc) {
        memFree(uncompCacheAlloc);
        uncompCacheAlloc = 0;
        uncompCacheBuffer = 0;
    }
}

void textureUnlock(_texture *t)
{
    TexCacheEntry *e = cache_006E5D80 + t->cacheIndex;
    int v = e->refs;
    e->refs = v - 1;
}

void padInitPadIndexMap()
{
    int i = 3;
    signed char *p = &padIndexMap[3];
    for (; i >= 0; i--)
        *p-- = i;
}

void worldRunWaterTask()
{
    if (world)
        worldRunWater(world);
}

void objectRemoveFromRunList(GameObject *o)
{
    if (o->runNode)
        listRemove(o->runNode);
}

#ifdef NONMATCHING
// store order: GCC emits the nmAlwaysPages store before `loaded`, retail after (9/11 identical)
void texAddAlwaysLoadedPage(int page)
{
    int n = nmAlwaysPages;
    nmAlwaysPages = n + 1;
    alwaysLoadedPage[n].page = page;
    alwaysLoadedPage[n].loaded = 0;
}
#endif

void engineClear()
{
    DisableIntc(2);
    RemoveIntcHandler(2, vblankHID);
    drawRemoveInterrupts();
}

float playerGetSlamDamageAdd(int level)
{
    return ((float)(level - 1) * D_00480554 + D_00480558) * D_0048055C;
}

void worldReleaseDoor(_worldHeader *w, int i)
{
    if (i >= 0)
        w->doors[i].flags &= 0xFFFE;
}

void enginePrintTasks()
{
    for (int i = 0; i < nmTasks; i++)
        ;
}
