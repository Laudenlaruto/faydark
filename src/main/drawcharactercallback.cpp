// Unit main/drawCharacterCallBack.
#include "player.h"
#include "netlobby.h"
#include "world.h"
#include "trigger.h"
#include "resource.h"
#include "debugrecall.h"

void playerRecallSpell();
void playerCheckRecallHotKey();
extern "C" int sprintf(char *dst, const char *fmt, ...);

// levelName as its parts: the level's file name, then the world's and the area's name for display.
struct LevelNames {
    char file[0x51];            // 0x00
    char world[0x50];           // 0x51
    char area[0x30];            // 0xA1
};
extern const char D_00484F10[];     // "%s_%s"
// The rest of the player skills' virtual table (SkillHead stops at getEnergyCost, 0x38). Kept out of player.h: adding
// to that header shifts the name hashing of hudAssignSpellBookSpell, which includes it (tools/fragile.py).
class SkillWithRamps : public SkillHead {
public:
    virtual void vfn7();                // 0x40
    virtual void vfn8();                // 0x48
    virtual void initRamps();           // 0x50: builds the skill's tables per rank
};
extern int nmPlayersAlive;
extern int playersAlive[4];
extern int gameNoDraw;
extern char hudNoDraw;
extern char coreLoadingScreenRunning;
void drawAutoMap();
void drawDome();
void gameLineDebugDraw();
void worldDrawWorld(_worldHeader *world);
extern int gamePause;
extern char hudNoController;
extern int gameRecallInhibit;
extern int saveOk;
extern int gameAutoMapMode;
struct MapPos {
    float x, y;
};
extern MapPos loc[];                // where the automap is drawn, per mode (3 for one player, then 3 for split screen)
extern float scale[];
extern MapPos scissor[];            // its clip rectangle's corner
extern float mapX, mapY, mapScale, mapScissorX, mapScissorY;
void checkSave(GameObject *o);
extern int gameDifficulty;
extern float worldDifficulty;

void gameMiscTaskSync()
{
    playerRecallSpell();
    playerCheckRecallHotKey();
}

// The scale of the item treasure: the world's difficulty times 3, 4 or 5 (by game difficulty).
float gameItemTreasureRamp()
{
    float scale = 3.0f;
    if (gameDifficulty == 2)
        scale = 4.0f;
    else if (gameDifficulty == 3)
        scale = 5.0f;
    return worldDifficulty * scale;
}

// The name of the level for display: the world's name, and the area's after an underscore when there is one.
void gameGetFullLevelName(char *dst)
{
    LevelNames *n = (LevelNames *)levelName;
    if (n->area[0])
        sprintf(dst, D_00484F10, n->world, n->area);
    else
        strcpy(dst, n->world);
}

// Whether `p` is within 480 units (on the ground plane) of the world's view center.
int gameCloseToCamera(Point3 *p)
{
    float range = 480.0f;
    int close = 0;
    if (p->x <= worldViewCenter.x + range && worldViewCenter.x - range <= p->x && p->y <= worldViewCenter.y + range &&
        worldViewCenter.y - range <= p->y)
        close = 1;
    return close;
}

// Whether a player of a network game has a shop open (the creature's flag 0x800000).
int gameSomeoneInShop()
{
    if (netNetworkMode) {
        for (int i = 0; i < nmPlayersAlive; i++) {
            if (player[playersAlive[i]].creature->flags & 0x800000)
                return 1;
        }
    }
    return 0;
}

// Draws the world: the auto map (when the HUD is shown), the world itself and the sky dome.
void gameDrawWorld()
{
    if (!gameNoDraw) {
        worldSetViewCenter();
        if (!coreLoadingScreenRunning && !hudNoDraw && world)
            drawAutoMap();
        worldDrawWorld(world);
        if (!coreLoadingScreenRunning)
            drawDome();
        gameLineDebugDraw();
    }
}

// Whether the game is paused: in a network game by the pause flag only; otherwise (after the first second) while the pause
// flag or the loading is set, or no controller is attached (and no dialog or cutscene runs).
int gameIsPaused()
{
    if (netNetworkMode)
        return gamePause;
    if (cutMode)
        return coreLoading;
    if (frameNm < 60)
        return 0;
    int paused = 0;
    if (gamePause || coreLoading || (hudNoController && !DLG_Active() && !cutMode))
        paused = 1;
    return paused;
}

// Whether saving is forbidden here: recall is inhibited, a dialog runs, a player cannot use the recall key, or an object
// (checkSave) says no.
int gameCheckNoSaveZone()
{
    if (gameRecallInhibit)
        return 1;
    if (DLG_Active())
        return 1;
    saveOk = 1;
    objectIterateRunLists(checkSave);
    for (int i = 0; i < nmPlayers; i++) {
        Creature *c = player[i].creature;
        if (c && ((Player *)c)->f530)
            return 1;
    }
    return saveOk == 0;
}

// The options (sound, controller, display, voice chat) as gamePushConfig saved them, for gamePopConfig.
struct GameConfig {
    int f00;                    // 0x00
    float brightness;           // 0x04
    float musicVolume;          // 0x08
    float sfxVolume;            // 0x0C
    int stereo;                 // 0x10
    int vibration;              // 0x14
    int dialogText;             // 0x18
    int subtitles;              // 0x1C
    int damageDisplay;          // 0x20
    int bloodLevel;             // 0x24
    int multiPlayerMarkers;     // 0x28
    int combatCamera;           // 0x2C
    int reverseCameraYaw;       // 0x30
    char pad34[0xC4 - 0x34];
    int chat;                   // 0xC4
    float commRecord;           // 0xC8
    float commThresh;           // 0xCC
    float commPlayback;         // 0xD0
    int commEnable;             // 0xD4
    int commEcho;               // 0xD8
};
extern GameConfig pushedConfig;
extern int soundStereoEnable;
extern float soundSfxVolume;
extern float soundMusicVolume;
extern int g_BloodLevel;
extern float engineBrightnessCorrection;
extern int padVibrationEnable;
extern int DLG_ShowDialogText;
extern int subtitlesOn;
extern int damageDisplayOn;
extern int gameMultiPlayerMarkersOn;
extern int gameCombatCamera;
extern int gameReverseCameraYaw;
extern int chatOn;
extern float commRecord;
extern float commThresh;
extern float commPlayback;
extern int commEcho;
extern int commEnable;

#ifdef NONMATCHING
// Draft, 25/39 aligned (same size): only the order of the loads (and so the registers) differs; retail loads stereo, sfx,
// music, blood level, brightness, then the rest in field order, which no order of these statements gives (the blood
// level's load always comes out first or last). Pop is the same code reversed and matches.
// Saves the options (the pause menu changes them and can cancel).
void gamePushConfig()
{
    pushedConfig.brightness = engineBrightnessCorrection;
    pushedConfig.musicVolume = soundMusicVolume;
    pushedConfig.sfxVolume = soundSfxVolume;
    pushedConfig.stereo = soundStereoEnable;
    pushedConfig.vibration = padVibrationEnable;
    pushedConfig.dialogText = DLG_ShowDialogText;
    pushedConfig.subtitles = subtitlesOn;
    pushedConfig.damageDisplay = damageDisplayOn;
    pushedConfig.bloodLevel = g_BloodLevel;
    pushedConfig.multiPlayerMarkers = gameMultiPlayerMarkersOn;
    pushedConfig.combatCamera = gameCombatCamera;
    pushedConfig.reverseCameraYaw = gameReverseCameraYaw;
    pushedConfig.chat = chatOn;
    pushedConfig.commRecord = commRecord;
    pushedConfig.commThresh = commThresh;
    pushedConfig.commPlayback = commPlayback;
    pushedConfig.commEcho = commEcho;
    pushedConfig.commEnable = commEnable;
}
#endif

// Restores the options saved by gamePushConfig.
void gamePopConfig()
{
    soundStereoEnable = pushedConfig.stereo;
    soundSfxVolume = pushedConfig.sfxVolume;
    soundMusicVolume = pushedConfig.musicVolume;
    g_BloodLevel = pushedConfig.bloodLevel;
    engineBrightnessCorrection = pushedConfig.brightness;
    padVibrationEnable = pushedConfig.vibration;
    DLG_ShowDialogText = pushedConfig.dialogText;
    subtitlesOn = pushedConfig.subtitles;
    damageDisplayOn = pushedConfig.damageDisplay;
    gameMultiPlayerMarkersOn = pushedConfig.multiPlayerMarkers;
    gameCombatCamera = pushedConfig.combatCamera;
    gameReverseCameraYaw = pushedConfig.reverseCameraYaw;
    chatOn = pushedConfig.chat;
    commRecord = pushedConfig.commRecord;
    commThresh = pushedConfig.commThresh;
    commPlayback = pushedConfig.commPlayback;
    commEcho = pushedConfig.commEcho;
    commEnable = pushedConfig.commEnable;
}

extern void *domeLump;
extern char modelClippingOn;
extern short domeAmbient[4] asm("c.1130");      // the dome's ambient light color (a static of drawDome)
void matMakeTrans(Matrix34 *m, Point3 p);
void matRot(Matrix34 *a, int axis, short angle);
void modelSetNoZWrite();
void lightDisableLocalLights();
void lightSetAmbientOnly();
void modelResetOptionalParams();
LumpEntry *lumpFindByType(void *lump, char *type, int index);

// Draws the sky dome around the camera; in the Hate levels and the intro it also turns.
void drawDome()
{
    if (!domeLump)
        return;
    Matrix34 m;
    matMakeTrans(&m, worldCameraPos);
    if (strcmp(levelName + 0x51, "hate1") == 0 || strcmp(levelName + 0x51, "hate3") == 0 ||
        strcmp(levelName + 0x51, "hatecut") == 0 || strcmp(levelName + 0x51, "intro") == 0)
        matRot(&m, 2, (short)(frameNm % 0x10000 * 3));
    modelClippingOn = 1;
    modelSetNoZWrite();
    lightDisableLocalLights();
    lightSetAmbientColor(domeAmbient);
    lightSetAmbientOnly();
    LumpEntry *vif;
    LumpEntry *tex;
    for (int i = 0; (vif = lumpFindByType(domeLump, "vif", i)) && (tex = lumpFindByType(domeLump, "tex", i)); i++) {
        modelDraw((_modelHeader *)vif->offset, (_texture *)tex->offset, 0, Point3(1000000.0f, 0.0f, 0.0f), &m, 0, -1, 0,
                  0);
    }
    modelResetOptionalParams();
    lightResetOptionalParams();
}

struct Font;
int fontStringSize(Font *f, char *text, int arg);
extern "C" unsigned int strlen(const char *s);

// Fits a player's name into `width` pixels of `font`: letters are cut off the end until it fits and "..." is added when
// anything was cut. The result goes to `out`.
void gameGetShortPlayerName(char *name, Font *font, int width, char *out)
{
    char buf[0x100];
    sprintf(buf, "%s", name);
    while (width < fontStringSize(font, buf, 100000))
        buf[strlen(buf) - 1] = 0;
    if (strlen(buf) != strlen(name))
        strcpy(buf + strlen(buf), "...");
    strcpy(out, buf);
}

extern int gamePlayersPresent;
extern int padFilter;
void scriptSetGameState(char *name, int value);
void gameNetKick(int keep);
extern short gameDeathTimer;
extern short gameDeathTimerSingle[4];
void gameDeathStart(int p);

// Watches for deaths: when every player is dead the death timer runs down (then the last act's intro replays after the
// final fight, or the game ends); otherwise the timer of each dead player counts down.
void gameCheckForDeathScreen()
{
    if (cutMode)
        return;
    if (gamePlayersPresent && nmPlayersAlive == 0) {
        if (nmPlayers == 0)
            return;
        if (!gameIsPaused()) {
            padFilter = 10;
            if (gameDeathTimer > 0) {
                gameDeathTimer--;
                if (gameDeathTimer == 0) {
                    if (strcmp(levelName + 0x51, "hate3") == 0 && nmPlayers == 1) {
                        gamePlayersPresent = 0;
                        scriptSetGameState("whichAct", -1);
                        strcpy(levelName, "actintro");
                        levelName[0x50] = -1;
                    } else {
                        gameNetKick(0);
                        gameDeathStart(0);
                    }
                }
            }
        }
    }
    if (nmPlayers == 0)
        return;
    if (nmPlayers == nmPlayersAlive)
        return;
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].hp <= 0 && gameDeathTimerSingle[i] > 0) {
            gameDeathTimerSingle[i]--;
            if (gameDeathTimerSingle[i] < 0)
                gameDeathTimerSingle[i] = 0;
        }
    }
}

// A trigger run by objectIterateRunLists: a "noSaveZone" trigger with a living player inside forbids saving.
void checkSave(GameObject *o)
{
    if (typeid(*o) != typeid(Trigger))
        return;
    Trigger *t = (Trigger *)o;
    if (t->script && strcmp(t->script, "noSaveZone") == 0) {
        for (int i = 0; i < nmPlayers; i++) {
            Creature *c = player[i].creature;
            if (c && player[i].hp > 0 && t->zoneMin.x <= c->pos.x && t->zoneMin.y <= c->pos.y &&
                c->pos.x <= t->zoneMax.x && c->pos.y <= t->zoneMax.y)
                saveOk = 0;
        }
    }
}

extern char objectVisUseCamCenter;

// Whether `p` lies within `range` (on the ground plane) of the view center, or of any player when objects are not judged
// from the camera.
int gamePositionVisible(Point3 *p, float range)
{
    if (objectVisUseCamCenter) {
        int visible = 0;
        if (p->x <= worldViewCenter.x + range && worldViewCenter.x - range <= p->x &&
            p->y <= worldViewCenter.y + range && worldViewCenter.y - range <= p->y)
            visible = 1;
        return visible;
    }
    int i;
    for (i = 0; i < nmPlayers; i++) {
        Creature *c = player[i].creature;
        if (c && p->x <= c->pos.x + range && c->pos.x - range <= p->x && p->y <= c->pos.y + range &&
            c->pos.y - range <= p->y)
            break;
    }
    return i != nmPlayers;
}

extern int globalIcons[0x98 / 4];       // the HUD's picture offsets in icons.lmp
void HUDInit(void);

// Loads the HUD icons shared by all the levels and starts the HUD.
void gameInitPostFrontend()
{
    void *icons = lumpLoad("icons.lmp");
    globalIcons[0x78 / 4] = lumpFind(icons, "noarrows.tex")->offset;
    globalIcons[0x7C / 4] = lumpFind(icons, "nohealth.tex")->offset;
    globalIcons[0x80 / 4] = lumpFind(icons, "nomana.tex")->offset;
    globalIcons[0x84 / 4] = lumpFind(icons, "nocamera.tex")->offset;
    globalIcons[0x90 / 4] = lumpFind(icons, "countarrows.tex")->offset;
    globalIcons[0x88 / 4] = lumpFind(icons, "counthealth.tex")->offset;
    globalIcons[0x8C / 4] = lumpFind(icons, "countmana.tex")->offset;
    globalIcons[0x94 / 4] = lumpFind(icons, "icslam.tex")->offset;
    globalIcons[0x70 / 4] = lumpFind(icons, "icfroststorm.tex")->offset;
    globalIcons[0x64 / 4] = lumpFind(icons, "icroot.tex")->offset;
    HUDInit();
}

extern int localNmPlayersAlive;
extern int lastNmLocalPlayersAlive;
extern int validLocalPlayer;
extern int localPlayersAlive[];
int netPlayerIsLocal(int p);

// Lists the living players (and, among them, the ones on this machine) in playersAlive / localPlayersAlive.
void enumerateAlivePlayers()
{
    lastNmLocalPlayersAlive = localNmPlayersAlive;
    validLocalPlayer = -1;
    nmPlayersAlive = 0;
    localNmPlayersAlive = 0;
    for (int i = 0; i < nmPlayers; i++) {
        Creature *c = player[i].creature;
        if (c && !(c->flags & 8)) {
            playersAlive[nmPlayersAlive++] = i;
            if (netPlayerIsLocal(i)) {
                localPlayersAlive[localNmPlayersAlive++] = i;
                if (validLocalPlayer == -1)
                    validLocalPlayer = i;
            }
        }
    }
}

void engineRemoveTask(void (*task)(void));
extern char deathState;
extern char deathNetHack;
extern int engineDisplayDisable;
int hudFadeScreen(int speed);
void MC_LoadRamSlot(void);
char *MC_GetLoadName(void);
extern "C" int strcmp(const char *a, const char *b);

// The death screen's steps: fade out, reload the saved game, then wait until the saved level is the one loaded.
void gameDeath()
{
    switch (deathState) {
    case 0:
        if (hudFadeScreen(4) == 0x80)
            deathState++;
        break;
    case 1:
        engineDisplayDisable = 1;
        if (deathNetHack)
            netNetworkMode = 1;
        MC_LoadRamSlot();
        deathState++;
        break;
    case 2:
        if (levelName[0] == 0) {
            char name[0x40];
            gameGetFullLevelName(name);
            if (strcmp(name, MC_GetLoadName()) == 0)
                engineRemoveTask(gameDeath);
        }
        break;
    }
}

extern char startEntranceName[];
extern char engineCurrentLevelName[];
extern float gamePlayerLightAttenuate;
extern char cheatOn;
extern char gameOver;
extern char levelSeeds[];
extern char objectDrawEnable;
extern char floorDrawEnable;
void MC_NewGame(int slot);
void textInit(void);
void commInit(void);
void removeAllQuestsFromLog(void);
void playerGlobalInit(void);
void scriptSuperClear(void);
void scriptClearAllGameState(void);
void scriptSetGameState(char *name, int value);
extern "C" void *memset(void *dst, int c, unsigned int n);

#ifdef NONMATCHING
// Draft, 40/51 aligned (same size): retail keeps the stores in source order (startEntranceName, objectDrawEnable, the level
// names, lighting, flags...), ours lets the scheduler move them around (the char-array stores don't alias each other here).
// Starts a new game's state: the level names and the display flags are reset and every subsystem is cleared.
void gameResetGameState()
{
    strcpy(startEntranceName, "");
    objectDrawEnable = 1;
    engineCurrentLevelName[0] = 0;
    levelName[0xF2] = 0;
    gamePlayerLightAttenuate = 1.0f;
    floorDrawEnable = 1;
    gameAutoMapMode = 2;
    gameRecallInhibit = 0;
    cheatOn = 0;
    gameNoDraw = 0;
    hudNoDraw = 0;
    levelName[0x51] = 0;
    gameOver = 0;
    MC_NewGame(0);
    textInit();
    memset(levelSeeds, 0, 0x1000);
    commInit();
    removeAllQuestsFromLog();
    playerGlobalInit();
    scriptSuperClear();
    scriptClearAllGameState();
    scriptSetGameState("needPlayers", 1);
}
#endif

extern float gameCameraShake;
void padBigRumble(int pad, float strength, float power);

// Shakes the camera by `amount` (it only grows until the next frame) and, unless `quiet`, rumbles the pad of each living
// player in proportion.
void gameSetCameraShake(float amount, bool quiet)
{
    if (gameCameraShake < amount)
        gameCameraShake = amount;
    if (!quiet) {
        for (int i = 0; i < nmPlayers; i++) {
            if (player[i].creature && player[i].hp > 0)
                padBigRumble(i, amount * 3.0f * 0.016666666f, 1.0f);
        }
    }
}

class Vehicle {
public:
    void Kick();
};
int netGetLocalPlayerNm(int i);
void msgHudSetPlayerBusy(char p, char busy);
void debugClearStartMenu(void);
void invShutDown(int p);
void hudKick(void);
void MC_Kick(void);
void shopKick(void);

// Closes everything the local players could have open (menus, inventory, shop, memory card screens) in a network game; with
// `keep` 0 it also kicks the vehicle (f530) of every living player.
void gameNetKick(int keep)
{
    if (netNetworkMode) {
        msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
        debugClearStartMenu();
        invShutDown(0);
        hudKick();
        MC_Kick();
        shopKick();
        if (keep == 0) {
            for (int i = 0; i < nmPlayersAlive; i++) {
                Player *p = (Player *)player[playersAlive[i]].creature;
                if (p->f530)
                    ((Vehicle *)p->f530)->Kick();
            }
        }
    }
}

// The icon (in the buttons' picture list) of a pad button mask; -1 for none.
int gameButtonToIcon(int button)
{
    if (button == 0x80)
        return 0x7D;
    if (button == 0x20)
        return 0x7B;
    if (button == 0x10)
        return 0x7C;
    if (button == 0x40)
        return 0x7E;
    if (button == 0x8000)
        return 0x7F;
    if (button == 0x2000)
        return 0x80;
    if (button == 0x1000)
        return 0x81;
    if (button == 0x4000)
        return 0x82;
    if (button == 4)
        return 0x83;
    if (button == 1)
        return 0x84;
    if (button == 8)
        return 0x85;
    return button == 2 ? 0x86 : -1;
}

// The creature of the player closest to `from` (squared distance, from a huge start value), or 0 when no player exists.
Creature *gameFindClosestPlayer(Point3 from)
{
    Point3 *at = &from;
    Creature *closest = 0;
    float best = 100000000000.0f;
    for (int i = 0; i < nmPlayers; i++) {
        Creature *c = player[i].creature;
        if (c) {
            Point3 *pos = &c->pos;
            float dx = pos->x - at->x;
            float dy = pos->y - at->y;
            float dz = pos->z - at->z;
            float d = dx * dx + dy * dy + dz * dz;
            if (d < best) {
                best = d;
                closest = c;
            }
        }
    }
    return closest;
}

#ifdef NONMATCHING
// Draft, 15/38 aligned (0x8c vs 0x98): retail selects the byte offsets of the x and y entries separately (movz/movn on
// mode*8 + 0/0x18 and mode*8 + 4/0x1C, no shared index); `loc[i].x`/`.y` with one index shares it, and float indexes
// (mode*2 or mode*2+6) shift after the select.
// Places the automap on the screen: its position, scale and clip rectangle depend on the map mode and on whether the
// screen is split.
void gameAutoMapInit(int level)
{
    map::init(level);
    int mode = gameAutoMapMode;
    int i = nmPlayers < 2 ? mode : mode + 3;
    mapX = loc[i].x;
    mapY = loc[i].y;
    mapScale = scale[mode];
    mapScissorX = scissor[i].x;
    mapScissorY = scissor[i].y;
}
#endif

// Lets every player skill build its tables of values per rank.
void gameInitSkillRamps()
{
    for (int i = 1; skills[i]; i++)
        ((SkillWithRamps *)skills[i])->initRamps();
}

// The sound of the camera's own footsteps (-2 is the "camera" player).
void specialSoundHandler(int who, Point3 pos)
{
    if (who == -2)
        gameFootstepSound(pos, 0, 0, 0);
}
