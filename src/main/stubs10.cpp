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

void msgInventoryGridDropItem(int a, int b, char c, int d, int e, int f, int g)
{
    unsigned char buf[0x190];
    buf[0] = 0;
    buf[1] = a;
    *(short *)(buf + 2) = d;
    *(int *)(buf + 4) = b;
    *(short *)(buf + 8) = e;
    buf[10] = c;
    buf[11] = f;
    buf[12] = g;
    netSendMessage(invMsgHandle, buf, 13);
}

void msgHudSavePoint(Savepoint *p)
{
    unsigned char buf[0x190];
    buf[0] = 4;
    buf[1] = 4;
    buf[2] = 4;
    buf[3] = 4;
    *(Savepoint **)(buf + 4) = p;
    netSendMessage(hudMsgHandle, buf, 8);
}

void msgHudAssignSpellBookSpell(int a, int b, int c, long d)
{
    unsigned char buf[0x190];
    buf[0] = 1;
    buf[1] = a;
    buf[2] = b;
    buf[3] = 0;
    *(int *)(buf + 4) = c;
    *(long *)(buf + 8) = d;
    netSendMessage(hudMsgHandle, buf, 16);
}

void msgInvItemSetAttributes(int a, int b, char *c, item::description *d)
{
    unsigned char buf[0x190];
    buf[0] = 8;
    buf[1] = a;
    *(short *)(buf + 2) = 0;
    *(int *)(buf + 4) = b;
    *(char **)(buf + 8) = c;
    *(item::description **)(buf + 12) = d;
    netSendMessage(invMsgHandle, buf, 16);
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

void msgInventoryAdjustSkill(int a, char b, long long c)
{
    unsigned char buf[0x190];
    buf[0] = 7;
    buf[1] = a;
    buf[2] = b;
    buf[3] = 0;
    *(int *)(buf + 4) = (int)c;
    netSendMessage(invMsgHandle, buf, 8);
}

int hudGetButtonIcon(int button)
{
    if (button == 0x10)
        return 0x7C;
    if (button == 0x20)
        return 0x7B;
    if (button == 0x40)
        return 0x7E;
    if (button == 0x80)
        return 0x7D;
    return 0;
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

void msgEquipItem(int slot, item::description *d, int hand)
{
    unsigned char buf[0x190];
    buf[0] = 1;
    buf[1] = hand;
    *(short *)(buf + 2) = slot;
    *(item::description **)(buf + 4) = d;
    netSendMessage(invMsgHandle, buf, 8);
}

void msgUnequipItem(int slot, item::description *d)
{
    unsigned char buf[0x190];
    buf[0] = 2;
    buf[1] = 0;
    *(short *)(buf + 2) = slot;
    *(item::description **)(buf + 4) = d;
    netSendMessage(invMsgHandle, buf, 8);
}

void msgDrinkPotion(int a, int b, int c, int d, int e)
{
    unsigned char buf[0x190];
    buf[0] = 10;
    buf[1] = a;
    *(short *)(buf + 2) = b;
    *(short *)(buf + 4) = c;
    *(short *)(buf + 6) = d;
    *(short *)(buf + 8) = e;
    netSendMessage(invMsgHandle, buf, 10);
}

void msgInventoryExit(int a, int b, int c)
{
    unsigned char buf[0x190];
    buf[0] = 4;
    buf[1] = a;
    buf[2] = b;
    buf[3] = c;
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

int worldGetDoorHeight(_worldHeader *w, int i)
{
    if (i < 0)
        return 0;
    return w->subs[w->doors[i].sub].height;
}

void worldSetDoorHeight(_worldHeader *w, int i, float h)
{
    if (i >= 0)
        w->subs[w->doors[i].sub].height = (int)h;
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
