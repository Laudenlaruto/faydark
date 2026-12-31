// The game's side of the object test: starts the game as main() does, without what draws, and loads a level with everything in it.
#include "../../src/main/objectlists.h"
#include "../../src/main/list.h"
#include "objecttest.h"
#include <typeinfo>

extern char gameHeap[];
extern int gameHeapSize;
void memInit(void *, int);
void cdInit();
void emathInit();
void textureAllocateCacheBuffer();
void textureInit(int, int);
void blockAllocInit();
void soundInit(float);
void scriptInit();
void animInit();
void objectInit();
void worldInit();
void floorInit();
void P_Init();
void lightInit();
void cutInitNet();
void commInitNet();
void DLG_InitNet();
void hudInitNet();
void inventoryInitNet();
void textInitNet();
void shopInitNet();
namespace item { void picInit(); }
void MC_Init(int);
void DLG_Init();
void gameobjInit();
void gameBoot();
void gameInit();
void gameInitGlobalSounds();
void lumpLock(int);
void gameLoadWorld(char *);
extern char levelName[], engineCurrentLevelName[];
extern int nmPlayers;
extern char coreLoadingScreenRunning;
extern ListHead offTheGrid_00486890;
extern unsigned eRandState, syncRandState;
struct LevelInfo {              // as in drawcharactercallback.cpp
    char *name;
    float a, b;
    int c;
    float d, e, f;
    int g, h, i;
    float j;
    int k;
    short l[4];
    unsigned short m;
};
extern unsigned long long *gstart, *glistp;
static unsigned long long drawn[0x10000] __attribute__((aligned(64)));
extern LevelInfo levelInfo[] asm("list.1073");

extern "C" const char *levelInTable(int number) { return levelInfo[number].name; }

extern "C" void loadLevel(const char *level, const char *entrance, unsigned random)
{
    memInit(gameHeap, gameHeapSize);
    cdInit();
    emathInit();
    textureAllocateCacheBuffer();
    textureInit(0x200000, 0x200000);
    blockAllocInit();
    listInit();
    soundInit(1.0f);
    scriptInit();
    animInit();
    objectInit();
    worldInit();
    floorInit();
    lumpLoad((char *)"engine.lmp");
    lumpLoad((char *)"font.lmp");
    lumpLock(100000);
    P_Init();
    lightInit();
    cutInitNet();
    commInitNet();
    DLG_InitNet();
    hudInitNet();
    inventoryInitNet();
    textInitNet();
    shopInitNet();
    item::picInit();
    MC_Init(0);
    DLG_Init();
    gameobjInit();
    gameBoot();
    gameInit();
    lumpLoad((char *)"mouth.lmp");
    lumpLoad((char *)"gtext.lmp");
    lumpLoad((char *)"interfac.lmp");
    lumpLock(100);
    lumpLoad((char *)"fx.lmp");
    lumpLock(50);
    gameInitGlobalSounds();
    strcpy(levelName + 0x51, level);
    strcpy(levelName + 0xA1, entrance);
    levelName[0xF1] = -1;
    strcpy(engineCurrentLevelName, level);
    nmPlayers = 1;
    coreLoadingScreenRunning = 1;           // so that nobody starts it
    gstart = glistp = drawn;                // one level fades the picture while it loads
    eRandState = syncRandState = random;
    gameLoadWorld(levelName + 0x51);
}

static void visit(ListHead *list, void (*tell)(const ObjectSeen *))
{
    __listNode *n;
    for (ListSafeIterator it(list, 0); (n = it.back) != 0; it.next()) {
        GameObject *o = (GameObject *)n->object;
        ObjectSeen s;
        s.type = typeid(*o).name();
        s.name = o->name;
        s.tags = o->tags;
        s.pos = &o->pos.x;
        s.radius = o->radius;
        s.height = o->height;
        s.flags = o->flags;
        s.heading = o->heading;
        s.seed = o->seed;
        s.c28 = o->c28;
        s.c29 = o->c29;
        s.object = o;
        tell(&s);
    }
}

extern "C" void visitObjects(void (*tell)(const ObjectSeen *))
{
    for (int y = 0; y < 120; y++)
        for (int x = 0; x < 120; x++) {
            visit(&objectGrid[y][x], tell);
            visit(&ghostObjectGrid[y][x], tell);
        }
    visit(&offTheGrid_00486890, tell);
}

#include "../../src/main/animationstate.h"
void evaluateAnimation(AnimationState *a, bool all);
extern "C" int pose(void *object, float seconds, const short **rows)
{
    Creature *c = (Creature *)(GameObject *)object;
    if (!(c->flags & 0x20) || !c->animation.count)
        return 0;
    Point3 step;
    Point2 speed;
    short turn;
    animAdvanceAnimationTime(&c->animation, seconds, &step, &speed, &turn);
    evaluateAnimation(&c->animation, false);
    if (!c->animation.current)
        return 0;
    *rows = (const short *)((char *)c->animation.current + 0x10);
    return *(short *)((char *)c->animation.current + 8);
}

extern "C" void randomStates(unsigned *a, unsigned *b)
{
    *a = eRandState;
    *b = syncRandState;
}
