// The game's side of the play test: a new game in a level, then one step of it at a time, as gameLoop() does it, without what draws.
#include "../../src/main/objectlists.h"
#include "../../src/main/animationstate.h"
#include "../../src/main/player.h"
#include "../../src/main/playergold.h"
#include "../../src/main/pad.h"
#include "../../src/main/camera.h"
#include "../../src/main/texture.h"
#include "playtest.h"

void playerInit(int p, int race, char *name, signed char look0, signed char look1, signed char look2, signed char look3, char *stats);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void worldRunWaterTask();
void inventoryInit();
void gameSetObjectVis();
void plotRouteTask();
void gameMiscTaskSync();
void textMessageProcess();
void commProcess();
void startNewWorld();
void scriptRun();
void enumerateAlivePlayers();
void P_Clear();
void coreGameStep(int n, int unused);
void animFrame();
void cdProcess();
extern char levelName[];
extern int nmPlayers, gamePlayersPresent, gameDifficulty, frameNm, drawFrameNm, coreLoading;
extern char coreLoadingScreenRunning, worldDrawEnable;
extern unsigned eRandState, syncRandState, asyncRandState;
extern unsigned long long *gstart, *glistp;
extern padStateData stateData[];
extern struct pad pad[4];
static unsigned long long drawn[0x10000] __attribute__((aligned(64)));

extern "C" void newGame(const char *level, int race, unsigned random, int draws)
{
    startGame(draws);
    eRandState = syncRandState = asyncRandState = random;
    nmPlayers = 1;
    gameDifficulty = 1;
    playerInit(0, race, (char *)"Tester", 0, 0, 0, 0, 0);
    gamePlayersPresent = 1;
    engineAddTask(worldRunWaterTask, 0, (char *)"runwater", 2);
    inventoryInit();
    engineAddTask(gameSetObjectVis, 0, (char *)"gameSetObjectVis", 0);
    engineAddTask(plotRouteTask, 1000, (char *)"plotroute", 0);
    engineAddTask(gameMiscTaskSync, 1, (char *)"gameMiscSync", 0);
    engineAddTask(textMessageProcess, 123, (char *)"textMessageProcess", 0);
    engineAddTask(commProcess, 124, (char *)"commProcess", 0);
    coreLoadingScreenRunning = 1;           // so that nobody starts it
    gstart = glistp = drawn;                // some levels draw a little while they load
    levelName[0x51] = 0;
    levelName[0xF2] = 0;
    strcpy(levelName, level);
    levelName[0x50] = -1;
    frameNm = 0;
    if (gameCam)
        gameCam->Reset(1, 1);               // with the middle one of the three distances, as gameLoop() begins
    startNewWorld();
    scriptRun();
    enumerateAlivePlayers();
    P_Clear();
    coreLoading = 0;
    coreLoadingScreenRunning = 0;
    frameNm = 0;
    if (draws)
        worldDrawEnable = 1;
}

extern "C" void gameFrame(const PadBytes *bytes)
{
    gstart = glistp = drawn;
    padProcessData(&pad[0], (padUnprocessedData *)bytes, &stateData[0]);
    coreGameStep(1, 0);
    animFrame();
    cdProcess();
    drawFrameNm++;
}

void engineFrameStart(unsigned int color, bool noSlide);
void engineRunTasks(int mask, int which);
void texProcessLoad(int page);
void texProcessDecompress();
namespace item { void picProcess(); }
extern int coreClearColor;

extern "C" void beginDrawnFrame() { engineFrameStart(coreClearColor, false); }

extern "C" void drawnFrame(const PadBytes *bytes)
{
    padProcessData(&pad[0], (padUnprocessedData *)bytes, &stateData[0]);
    for (int i = 0; i < 4; i++)
        pad[i].timeout = 30;                // the controller answers, or a message covers the picture
    coreGameStep(1, 0);
    animFrame();
    engineRunTasks(0, 1);
    cdProcess();
    texProcessLoad(-1);
    item::picProcess();
    texProcessDecompress();
    drawFrameNm++;
}

struct _drawRecord {            // as in drawaddtolist.cpp
    unsigned int tag;
    int flags;
    _texture *texture;
    _drawRecord *next;
};
extern _drawRecord *drawHead[2][8];
extern _worldHeader *world;
extern char *texturePageLoc[17];
extern int writeBuffer, texturesAreLoading;
extern int textureBufferStart asm("_textureBufferStartAddress_0048695C");

extern "C" int seeRecord(int number, RecordSeen *s)
{
    for (int list = 0; list < 8; list++)
        for (_drawRecord *r = drawHead[writeBuffer ^ 1][list]->next; r; r = r->next)
            if (!number--) {
                s->tag = r->tag, s->flags = r->flags, s->list = list;
                s->texture = r->texture ? (unsigned)((char *)r->texture - gameMemory) : 0;
                return 1;
            }
    return 0;
}

extern "C" void seeDrawing(DrawState *s)
{
    s->listBytes = (char *)glistp - (char *)gstart;
    s->texturesLoading = texturesAreLoading;
    s->asyncRandom = asyncRandState;
    s->alwaysLoaded = texturePageLoc[9] ? (unsigned)(texturePageLoc[9] - gameMemory) : 0;
    s->pages = world && world->segmentCache ? (unsigned)((char *)(void *)world->segmentCache - gameMemory) : 0;
    s->random = eRandState, s->syncRandom = syncRandState;
    s->texturePlace = textureBufferStart;
}

extern "C" int seeCreature(void *object, CreatureSeen *s)
{
    Creature *c = (Creature *)(GameObject *)object;
    if (!(c->flags & 0x20))
        return 0;
    s->hitPoints = c->hitPoints;
    s->damageTaken = c->damageTaken;
    s->state = c->state;
    s->stateTimer = c->stateTimer;
    s->slots = c->animation.count;
    for (int i = 0; i < s->slots && i < 8; i++) {
        s->position[i] = c->animation.slots[i].position;
        s->weight[i] = c->animation.slots[i].weightIn;
    }
    return 1;
}

extern "C" const unsigned char *playerRecord(int *size)
{
    *size = sizeof(PlayerGold);
    return (const unsigned char *)&player[0];
}

void objectUpdateInGrid(GameObject *o);
short iatan2(float y, float x);
float icos(int a);
float isin(int a);
// The `number`th of the living enemies in the grid's order (they come round again): the player gets a place in front of it, on its side, and looks at it.
extern "C" int nextFight(Spot *s, unsigned number)
{
    Creature *me = player[0].creature;
    if (!me)
        return 0;
    for (int round = 0; round < 2; round++) {
        unsigned n = 0;
        for (int k = 0; k < 120 * 120; k++) {
            for (__listNode *l = objectGrid[k / 120][k % 120].first; l; l = l->next) {
                GameObject *o = (GameObject *)l->object;
                if (!o || (o->flags & 0x60) != 0x20 || (o->flags & 0x8008))
                    continue;
                Creature *c = (Creature *)o;
                if (c->hitPoints <= 0 || !c->isEnemy(me))
                    continue;
                if (n++ != number)
                    continue;
                s->x = c->pos.x + icos(c->heading) * 30.0f;
                s->y = c->pos.y + isin(c->heading) * 30.0f;
                s->z = c->pos.z;
                s->heading = c->heading + 0x8000;
                s->hp = 400.0f;
                return 1;
            }
        }
        if (!n)
            return 0;
        number %= n;
    }
    return 0;
}

extern "C" void movePlayer(const Spot *s)
{
    Creature *me = player[0].creature;
    me->pos = Point3(s->x, s->y, s->z);
    me->heading = s->heading;
    player[0].hp = s->hp;
    objectUpdateInGrid(me);
}
