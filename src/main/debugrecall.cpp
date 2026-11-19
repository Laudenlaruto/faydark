// Unit main/debugRecall: the debug and pause menu helpers.
#include "net.h"
#include "gameobject.h"
#include "trigger.h"
#include "objectlists.h"
#include "debugrecall.h"
#include "netlobby.h"
#include "texture.h"        // _worldHeader

extern "C" char *strcpy(char *, const char *);
extern char levelName[];
extern int gamePause;
extern int gameControlPaused;
extern char particlesPaused;
extern char startMenuState_004841C8;
extern char debugPauseMenuOn;
extern char exitToMenuMode;
int soundGetStreamPlayStatus(int stream);
void soundFadeStream(int stream);
void msgHudSetPlayerBusy(char player, char busy);
int netGetLocalPlayerNm(int i);
void pauseMenuFrameRun(void);
void engineRemoveTask(void (*task)(void));

// An object with flag 0x1000 set and 0x100000 clear is removed.
void killExpendableFunc(GameObject *o)
{
    if ((o->flags & 0x101000) == 0x1000)
        delete o;
}

extern int validLocalPlayer;
extern const char D_00463DE8[];     // "x:%d y:%d -- Mega %d, %d"
extern const char D_00463E08[];     // "x:%d y:%d"
extern const char D_00463E18[];     // "Build: %s,  %s\n"
extern const char D_00463E28[];     // "Dec 30 2003"
extern const char D_00463E38[];     // "18:58:39"
extern const char D_00463E48[];     // "Megatile seed %08x:%d\n"
extern "C" int sprintf(char *, const char *, ...);
Point3 getMegatileOriginalPosition(Point3 at);

// A float rounded to the nearest integer, halves away from zero.
inline int roundToInt(float f)
{
    return (int)(f >= 0.0f ? f + 0.5f : f - 0.5f);
}

// The debug overlay: where the local player stands (and which megatile that is), and the build date.
void showCoords(void)
{
    if (validLocalPlayer < 0 || validLocalPlayer >= nmPlayers)
        return;
    char buf[256];
    Creature *c = player[validLocalPlayer].creature;
    if (!c)
        return;
    Point3 pos = c->pos;
    if (pad.flags60 & 2)
        return;
    fontStart(smallFont, 7, 0x80404040, -1);
    if (world->megatiled) {
        Point3 mega = getMegatileOriginalPosition(pos);
        sprintf(buf, D_00463DE8, roundToInt(pos.x), roundToInt(pos.y), roundToInt(mega.x), roundToInt(mega.y));
    } else {
        sprintf(buf, D_00463E08, roundToInt(pos.x), roundToInt(pos.y));
    }
    fontPrintCentered(0x140, 10, buf, 10000);
    sprintf(buf, D_00463E18, D_00463E28, D_00463E38);
    fontPrintCentered(0x140, 0x1A, buf, 10000);
    if (world->megatiled) {
        sprintf(buf, D_00463E48, megatileSeed, megatileRot);
        fontPrintCentered(0x140, 0x28, buf, 10000);
    }
    fontEnd();
}

// Level cleanup pass 1: everything but push triggers, save points and NPCs that is deletable is poked (it wants to
// vanish) and the grid is swept for objects flagged to be killed.
void cleanUpFunc1(GameObject *o)
{
    if (typeid(*o) == typeid(PushTrigger))
        return;
    if (typeid(*o) == typeid(Savepoint))
        return;
    if (typeid(*o) == typeid(NPC))
        return;
    if (o->flags & 0x100000) {
        o->msg_poke(0);
        objectIterateGrid(killExpendableFunc);
    }
}

// Level cleanup pass 2: everything that is not a player is hurt by the player for 300 (gold is picked up instead,
// containers and charmable objects run one more step first), then the grid is swept for what died.
void cleanUpFunc2(GameObject *o)
{
    if (o->flags & 0x40)
        return;
    if (typeid(*o) == typeid(Gold)) {
        o->msg_collision(player[0].creature);
        return;
    }
    o->msg_hurt(300.0f, player[0].creature, 0x40);
    if (o->flags & 0x20)
        o->msg_run();
    if (typeid(*o) == typeid(Container))
        o->msg_run();
    objectIterateGrid(killExpendableFunc);
}

// Closes the debug pause menu, giving the game back to the player.
void debugClearStartMenu(void)
{
    if (debugPauseMenuOn) {
        startMenuState_004841C8 = 0;
        exitToMenuMode = 0;
        if (!netNetworkMode) {
            gamePause = 0;
            particlesPaused = 0;
        }
        debugPauseMenuOn = 0;
        msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
        engineRemoveTask(pauseMenuFrameRun);
    }
}

void debugClearStartMenu(void);

// Colours the lines of a level list: the level being played (7 when a line is no level, 6 for the other levels, 0 for the
// current one). Indexed (`menu[i]`) so the name is read again for the call, as retail does; the colour is stored as 0 and
// then 6.
void colorLevelNames(Menu *menu)
{
    int current = MC_NameToAct(levelName + 0x51);
    for (int i = 0; menu[i].name; i++) {
        int act = MC_NameToAct(menu[i].name);
        if (act == -1) {
            menu[i].color = 7;
        } else {
            menu[i].color = 0;
            if (act != current)
                menu[i].color = 6;
        }
    }
}

// Starts the level `name` from the debug menu.
void newLevel(char *name)
{
    strcpy(levelName, name);
    levelName[0x50] = -1;
    debugClearStartMenu();
    gamePause = 0;
    gameControlPaused = 0x3C;
    particlesPaused = 0;
    startMenuState_004841C8 = 0;
    if (soundGetStreamPlayStatus(0) & 0x40)
        soundFadeStream(0);
}

extern int GLISTSIZE;
extern unsigned long long *glistp;
extern unsigned long long *gstart;
extern const char D_004842F0[];     // "lava3"
extern const char D_00463DD8[];     // "pauseMenu"
extern "C" int strcmp(const char *, const char *);
extern int jumping;

// A per-player block of the controller state (0x58 bytes each, starting at `pad`).
struct PlayerPad {
    char pad00[0xC];
    unsigned int buttons;       // 0xC: bit 11 = start
    char pad10[0x58 - 0x10];
};

#ifdef NONMATCHING
// Draft, 175/228 aligned, 0x37c vs retail's 0x390: the guard matches to 0x124 except `gameCam->f34 ^ 1` (retail tests
// `xori 1; bnezl`, ours `li 1; bnel`); the rest differs in the shape of the loop (retail keeps `mainMenu`, `pad` and
// `levelName` bases in s-registers the other way round, and branches on `startMenuState` after the call to MC_Busy with
// `sltiu a2` computed once in the delay slot, for the three stores of the toggled value).
// Opens the pause menu of a player who presses start (and closes it again when it is the main menu), unless the game is
// in a state that does not allow it (paused, cutscene, loading, jump gate, dialog...).
void debugCheckForPauseMenuStart(void)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        if (coreLoading || recallOn)
            return;
        if ((!gameIsPaused() && !cutMode && !jumpGateJumping() && !hudNetWaiting &&
             (netNetworkMode || (!(gameCam->f34 ^ 1) && !DLG_Active())) &&
             !(player[netGetLocalPlayerNm(0)].creature && (player[netGetLocalPlayerNm(0)].creature->flags & 0x400000))) ||
            startMenuState_004841C8) {
        for (int i = 0; i < nmPlayers; i++) {
            if (!netPlayerIsLocal(i))
                continue;
            if (!(((PlayerPad *)&pad)[i].buttons & 0x800))
                continue;
            if (!netNetworkMode && player[i].hp <= 0.0f)
                continue;
            if (MC_Busy())
                continue;
            if (startMenuState_004841C8 && menu_004842D4 != mainMenu)
                continue;
            menuPlayerNm = i;
            char toggled = !startMenuState_004841C8;
            if (!startMenuState_004841C8) {
                startMenuState_004841C8 = toggled;
                msgHudSetPlayerBusy(menuPlayerNm, 1);
                if (!netNetworkMode) {
                    gamePause = 1;
                    particlesPaused = 1;
                }
                if (MC_Debug) {
                    if (*(int *)((char *)&pad + 8) == 0x803)
                        menu_004842D4 = superMainMenu;
                    else
                        menu_004842D4 = mainMenu;
                } else {
                    menu_004842D4 = mainMenu;
                }
                if (strcmp(levelName + 0x51, D_004842F0) == 0)
                    useRaceMenu = 1;
                else
                    useRaceMenu = 0;
                if (useRaceMenu)
                    menu_004842D4 = raceMainMenu;
                menuSetPos(menu_004842D4, 0);
                menuNm_004842D0 = 0;
                coreInterfaceFlare(0);
                debugPauseMenuOn = 1;
                engineAddTask(pauseMenuFrameRun, 0x34, (char *)D_00463DD8, 1);
                waitNetExitCount = 0;
                return;
            }
            if (menu_004842D4 != mainMenu) {
                startMenuState_004841C8 = toggled;
                return;
            }
            if (debugPauseMenuOn) {
                startMenuState_004841C8 = 0;
                exitToMenuMode = 0;
                if (!netNetworkMode) {
                    gamePause = 0;
                    particlesPaused = 0;
                }
                debugPauseMenuOn = 0;
                msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
                engineRemoveTask(pauseMenuFrameRun);
            } else {
                startMenuState_004841C8 = toggled;
            }
            if (soundGetStreamPlayStatus(0) & 0x40)
                soundFadeStream(0);
            gameMaybeSaveConfig(0, 0);
            return;
        }
        }
    }
}
#endif

#ifdef NONMATCHING
// Draft, 137/237 aligned, 0x3d0 vs retail's 0x3c8: the logic and the item-class switch are retail's (the three copies of the
// 0x48-byte item are the by-value `item::description d`); retail keeps the page base as strength-reduced offsets in four stack
// slots (0xE4..0xF0: 0x1340 + page * 0x1208, the loop-entry test through $fp) and the page number in s2, ours takes other
// registers/slots. A local `pg` pointer to the page was worse (128/235 and 76/235).
extern const float D_004800CC;      // the share of an item's value that its sale brings
void removeItemFromInventory(int player, int index, int page, int a);
void playerRecomputeWeight(int player);

// Which of a page's classes an item belongs to: weapons are bows (1) or other (0), armor goes by its slot, and the third
// page's items by their slot too, except those of the last slot (-1: none).
static inline int itemClass(int page, item::description *d)
{
    int c = 0;
    switch (page) {
    case 0:
        c = d->entry->weaponKind == 4 ? 1 : 0;
        break;
    case 1:
        c = d->entry->armorKind;
        break;
    case 2:
        c = -1;
        if (d->entry->armorKind != 0xF)
            c = d->entry->armorKind;
        break;
    }
    return c;
}

// Level cleanup: everything that is not a player is hurt and swept away, then of the items in the first player's three
// pages only the most valuable of each class is kept; the others are sold off (their worth added to the gold).
void cleanUp(void)
{
    int gold = 0;
    objectIterateGrid(cleanUpFunc2);
    objectIterateGrid(cleanUpFunc1);
    for (int page = 0; page < 3; page++) {
        int best[16];
        for (int i = 15; i >= 0; i--)
            best[i] = 0;
        for (int i = 0; i < player[0].pages[page].used; i++) {
            item::description d = *(item::description *)&player[0].pages[page].slots[i];
            int c = itemClass(page, &d);
            if (c >= 0) {
                int v = item::getValue(&d);
                if (best[c] < v)
                    best[c] = v;
            }
        }
        for (int i = 0; i < player[0].pages[page].used; i++) {
            item::description d = *(item::description *)&player[0].pages[page].slots[i];
            int c = itemClass(page, &d);
            if (c >= 0) {
                int v = item::getValue(&d);
                if (v < best[c]) {
                    gold += (int)((float)v * D_004800CC);
                    removeItemFromInventory(0, i, page, 0);
                    i--;
                } else {
                    best[c]++;
                }
            }
        }
    }
    playerRecomputeWeight(0);
    player[0].gold += gold;
}
#endif

extern const char D_004636E0[];     // "ErrorCannotRecall"
extern const char D_004636F8[];     // "ErrorCannotRecallDead"
extern const char D_00463710[];     // "kelethin"
extern const char D_00463720[];     // "gnomehub"
extern const char D_00463730[];     // "beachhub"
extern const char D_004841D8[];     // "elfhub"
extern const char D_004841E0[];     // "elfhubn"
extern const char D_004841E8[];     // "airhub"
extern const char D_004841F0[];     // "None"
extern const char D_00463740[];     // "ErrorNoRecallTarget"
extern const char D_00463758[];     // "recallpotion"
extern const char D_00463780[];     // "ErrorNoRecallCharges"
extern const char D_004841F8[];     // "fx.lmp"
extern const char D_00463768[];     // "spel_gatescroll.anm"
extern int nmPlayersAlive;
extern int playersAlive[4];
int gameCheckNoSaveZone(void);
struct AnimationHeader;
void soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void *lumpFindResource(char *lump, char *name);

#ifdef NONMATCHING
// Draft, 167/204 aligned, 0x330 vs retail's 0x324: retail shares one `textGetString/hudSetInfoMessage(.., 180, -1, 0)` tail
// between the three early errors (ours emits it once per error; a single `error` pointer with one tail was worse, 155/202).
// The recall spell of player `who`: refused in a no-save zone, when dead, or at a hub level when
// the player has no recall target; away from a hub it uses up a recall potion of the third inventory page (and is refused
// without one). Then every living player is wrapped in a recall effect and the game resumes.
void debugRecall(int who)
{
    debugClearStartMenu();
    if (gameCheckNoSaveZone()) {
        hudSetInfoMessage(textGetString((char *)D_004636E0), 180, -1, 0);
        return;
    }
    if (player[who].hp <= 0.0f) {
        hudSetInfoMessage(textGetString((char *)D_004636F8), 180, -1, 0);
        return;
    }
    char *level = levelName + 0x51;
    int atHub = 1;
    if (strcmp(D_00463710, level) != 0 && strcmp(D_00463720, level) != 0 && strcmp(D_00463730, level) != 0) {
        if (strcmp(D_004841D8, level) != 0 && strcmp(D_004841E0, level) != 0)
            atHub = strcmp(D_004841E8, level) == 0;
    }
    if (atHub && strcmp((char *)&player[0] + 0x24, D_004841F0) == 0) {
        hudSetInfoMessage(textGetString((char *)D_00463740), 180, -1, 0);
        return;
    }
    int found = 0;
    if (!atHub) {
        PlayerGold *p = &player[who];
        if (p->creature && p->hp > 0.0f) {
            for (int i = 0; i < p->pages[2].used; i++) {
                if (strcmp(((item::description *)&p->pages[2].slots[i])->entry->name, D_00463758) == 0) {
                    found = 1;
                    if (--((item::description *)&p->pages[2].slots[i])->quantity == 0)
                        removeItemFromInventory(who, i, 2, 0);
                    break;
                }
            }
        }
    }
    if (!atHub && !found) {
        hudSetInfoMessage(textGetString((char *)D_00463780), 180, who, 0);
        return;
    }
    recallOn = 60;
    for (int i = 0; i < nmPlayersAlive; i++)
        new (blockAlloc(sizeof(RecallEffect))) RecallEffect(player[playersAlive[i]].creature->pos);
    soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_004841F8, (char *)D_00463768), 0, 1.0f);
    if (soundGetStreamPlayStatus(0) & 0x40)
        soundFadeStream(0);
    gamePause = 0;
    gameControlPaused = 0x3C;
    particlesPaused = 0;
}
#endif
