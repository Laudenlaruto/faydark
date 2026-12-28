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
    char pad000[0x18];
    short flag18;               // 0x18
    short cacheIndex;           // 0x1A
};
void *objectFindObject(char *name, GameObject **out, int mode);

struct TexCacheEntry {
    char pad000[8];
    unsigned short refs;        // 0x8
    char pad00A[2];
};

struct DoorEntry {
    char pad000[6];
    unsigned short flags;       // 0x6
    char pad008[0x18 - 8];
    short sub;                  // 0x18
    char pad01A[0x1C - 0x1A];
};

struct DoorSub {
    char pad000[0x1C];
    int height;                 // 0x1C
    char pad020[0x24 - 0x20];
};

struct _worldHeader {
    char pad000[0x20];
    DoorSub *subs;              // 0x20
    char pad024[0x54 - 0x24];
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
extern _worldHeader *world;
extern AlwaysPage alwaysLoadedPage[];
extern int nmAlwaysPages;
extern int vblankHID;
extern int nmTasks;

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

struct ModelPrimaryBone
{
    char pad000[6];
    signed char value;
    char pad007[3];
};

signed char modelGetPrimaryBone(_modelHeader *h, int i)
{
    ModelPrimaryBone *entries = (ModelPrimaryBone *)((char *)h + 0x28 + h->b26 * (h->b12 * 4 + 4));
    return entries[i].value;
}

class item {
public:
    struct description;
};

extern int shopMsgHandle;
extern int hudMsgHandle;
class Savepoint;

void msgShopSell(int a, int b, char c, int d, int e, int f, int g)
{
    unsigned char buf[0x190];
    buf[0] = 1;
    buf[1] = a;
    *(short *)(buf + 2) = d;
    *(int *)(buf + 4) = b;
    *(short *)(buf + 8) = e;
    buf[10] = c;
    buf[11] = f;
    buf[12] = g;
    netSendMessage(shopMsgHandle, buf, 13);
}

extern char deathNetHack;
extern char deathState;
extern char D_0046C540[];
void hudResetFadeScreen(int a);
void gameDeath();
int engineAddTask(void (*fn)(), int prio, char *name, int flags);
void gameDeathStart(int net)
{
    deathNetHack = net;
    deathState = 0;
    hudResetFadeScreen(0);
    engineAddTask(gameDeath, 0x14, D_0046C540, 0);
}

struct PlayerItems {
    char pad000[0x5588];
    item::description *slots[16];   // 0x5588
    char pad55C8[0x5DB0 - 0x55C8];
};
extern PlayerItems player[];

int inventoryItemCheckSlot(int p, item::description *d)
{
    for (int i = 0; i < 16; i++) {
        if (d == player[p].slots[i])
            return i;
    }
    return -100000000;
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

#ifdef NONMATCHING
// store order: GCC emits the nmAlwaysPages store before `loaded`, retail after (9/11 identical)
// FAKEMATCH: the farm's match stores nmAlwaysPages twice with an empty `do {} while (new_var)` in between
void texAddAlwaysLoadedPage(int page)
{
    «alwaysLoadedPage[nmAlwaysPages].page = page;
    alwaysLoadedPage[nmAlwaysPages].loaded = 0;
    nmAlwaysPages++;¦alwaysLoadedPage[nmAlwaysPages].page = page;
    alwaysLoadedPage[nmAlwaysPages++].loaded = 0;¦alwaysLoadedPage[nmAlwaysPages].loaded = 0;
    alwaysLoadedPage[nmAlwaysPages].page = page;
    nmAlwaysPages++;¦int n = nmAlwaysPages; alwaysLoadedPage[n].page = page;
    alwaysLoadedPage[n].loaded = 0;
    nmAlwaysPages = n + 1;»
}
#endif

void engineClear()
{
    DisableIntc(2);
    RemoveIntcHandler(2, vblankHID);
    drawRemoveInterrupts();
}

struct Font {
    char pad000[8];
    int f08;
    int f0C;
    int f10;
};
void textureInitTexture(_texture *t);

void fontInitFont(Font *f)
{
    f->f08 += (int)f;
    f->f0C += (int)f;
    f->f10 += (int)f;
    textureInitTexture((_texture *)f->f10);
}

extern int textureBufferStartAddress asm("textureBufferStartAddress_0048695C");
extern int textureBufferSize;
extern int textureMaxBlockSize;
extern char textureUncompBufferLocked;
void textureInternalInit();
void cacheClear();

void textureInit(int start, int end)
{
    int off = start & 0xFF;
    textureBufferStartAddress = (start + 0xFF) >> 8;
    textureBufferSize = (end - off) >> 8;
    textureInternalInit();
    textureMaxBlockSize = textureBufferSize - 1;
}

void textureLock(_texture *t)
{
    if (t->flag18) {
        TexCacheEntry *e = cache_006E5D80 + t->cacheIndex;
        e->refs = e->refs + 1;
    }
}

void texturePackDown()
{
    char v = textureUncompBufferLocked;
    if (v != 0 && v < 10)
        textureUncompBufferLocked = (unsigned char)textureUncompBufferLocked + 1;
    cacheClear();
}

void *objectFindObject(char *name)
{
    GameObject *o;
    objectFindObject(name, &o, 2);
    return o;
}

void enginePrintTasks()
{
    for (int i = 0; i < nmTasks; i++)
        ;
}
