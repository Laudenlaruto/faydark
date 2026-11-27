// Unit main/drawCharacterCallBack.
#include "player.h"
#include "netlobby.h"
#include "world.h"
#include "trigger.h"
#include "resource.h"
#include "mcconfig.h"
#include "debugrecall.h"

void playerRecallSpell();
void playerCheckRecallHotKey();

extern GameObject **mapObjList;
extern int gameShowEnemiesInMap;

#ifdef NONMATCHING
// Draft, 93/100 aligned (0x188 vs 0x190): same logic; retail shares the tails differently (cases 0 and 3 store their three
// values through one common store sequence, cases 1/2 and the enemy case share the final `*c = 0`).
// The map marker of object `index`: where it is, its heading and a color (a, b, c = the three channels) by whom it is: each
// player has its own, enemies (when shown) are red or blue. Returns 1, or -1 for an empty slot or a hidden enemy.
int drawCharacterCallBack(int index, Point3 *pos, short *heading, int *a, int *b, int *c)
{
    GameObject *o = mapObjList[index];
    if (!o)
        return -1;
    if (typeid(*o) == typeid(Player)) {
        switch (((Player *)o)->slot) {
        case 0:
            *a = 0xB6;
            *b = 0x2F;
            *c = 0x3A;
            break;
        case 1:
            *a = 0;
            *b = 0xBF;
            *c = 0;
            break;
        case 2:
            *a = 0xB4;
            *b = 0xB2;
            *c = 0;
            break;
        case 3:
            *a = 0x1D;
            *b = 0x20;
            *c = 0xA1;
            break;
        }
    } else {
        if (!gameShowEnemiesInMap)
            return -1;
        if (o->flags & 0x1000000) {
            *a = 0;
            *b = 0x40;
        } else {
            *a = 0x40;
            *b = 0;
        }
        *c = 0;
    }
    *pos = o->pos;
    *heading = o->heading;
    return 1;
}
#endif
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

// The options (sound, controller, display, voice chat) as gamePushConfig saved them, for gamePopConfig: a copy of the
// memory card's configuration.
extern MCConfig pushedConfig;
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

// Saves the options (the pause menu changes them and can cancel). The statement order is the one that gives retail's load
// order (found by the permuter): sfx, music, stereo, blood level, brightness, then the rest in field order.
void gamePushConfig()
{
    pushedConfig.sfxVolume = soundSfxVolume;
    pushedConfig.musicVolume = soundMusicVolume;
    pushedConfig.stereo = soundStereoEnable;
    pushedConfig.bloodLevel = g_BloodLevel;
    pushedConfig.brightness = engineBrightnessCorrection;
    pushedConfig.vibration = padVibrationEnable;
    pushedConfig.dialogText = DLG_ShowDialogText;
    pushedConfig.subtitles = subtitlesOn;
    pushedConfig.damageDisplay = damageDisplayOn;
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

struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void *lumpFindResource(char *lump, char *name);

// One step of eRand(): the global generator.
static inline unsigned int eRandStep()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

extern "C" char *strcat(char *dst, const char *src);

// Plays the sound of a hit: "hit_<material>" by what was hit (a creature's flags64 bits, or the armor the player wears in
// slot 4), then "_slsh" / "_slash" / "_pierce" / "_bludg" by the damage kind, and "_miss", "_lt", "_med" or "_hvy" by the
// damage against the hit points. `type` 0: `c` was hit; else the player `p`. Nothing for the damage kinds 0xC000.
void playHitSound(int type, Creature *c, int p, int kinds, float damage, int hit)
{
    char buf[0x40];
    char suffix[0x40];
    int material = 0;
    if (kinds & 0xC000)
        return;
    sprintf(buf, "hit_flesh");
    if (type == 0) {
        long long f = c->flags64;
        if (f & 0x800000000LL) {
            sprintf(buf, "hit_lthr");
            material = 2;
        } else if (f & 0x1000000000LL) {
            sprintf(buf, "hit_chnmail");
            material = 3;
        } else if (f & 0x2000000000LL) {
            sprintf(buf, "hit_mtlplate");
            material = 4;
        } else if (f & 0x10000000000LL) {
            sprintf(buf, "hit_bone");
            material = 5;
        } else if (f & 0x8000000000LL) {
            sprintf(buf, "hit_exo");
            material = 6;
        } else if (f & 0x4000000000LL) {
            sprintf(buf, "hit_stone");
            material = 7;
        } else if (f & 0x400000000LL) {
            sprintf(buf, "hit_cloth");
            material = 1;
        }
    } else {
        item::description *armor = player[p].equipped[4];
        if (armor) {
            long long f = armor->flags;
            if (f & 0x80000) {
                sprintf(buf, "hit_cloth");
                material = 1;
            } else if (f & 0x100000) {
                sprintf(buf, "hit_lthr");
                material = 2;
            } else if (f & 0x200000) {
                sprintf(buf, "hit_chnmail");
                material = 3;
            } else if (f & 0x400000) {
                sprintf(buf, "hit_mtlplate");
                material = 4;
            }
        }
    }
    if (kinds & 8) {
        if ((unsigned)(material - 6) < 2)
            sprintf(suffix, "_slsh");
        else
            sprintf(suffix, "_slash");
    } else if (kinds & 4)
        sprintf(suffix, "_pierce");
    else if (material == 5)
        sprintf(suffix, "_bludg");
    else
        sprintf(suffix, "_bludg");
    if (!hit)
        strcat(suffix, "_miss.anm");
    else {
        float ratio = damage / (type == 0 ? c->maxHitPoints : player[p].hpv.maxHp);
        if (ratio < 0.25f)
            strcat(suffix, "_lt.anm");
        else if (ratio < 0.6f)
            strcat(suffix, "_med.anm");
        else
            strcat(suffix, "_hvy.anm");
    }
    strcat(buf, suffix);
    if (type == 0)
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", buf), c, 1.0f);
    else
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", buf), player[p].creature, 1.0f);
}

// Plays the footstep sound at `at`: in water, or by the armor worn (`flags` bits 0x400000 plate, 0x200000 chainmail,
// 0x100000 leather, any other of 0x780000 cloth; no armor, no sound), a random one of the variants.
void gameFootstepSound(Point3 at, int water, int unused, int flags)
{
    char name[0x80];
    if (water) {
        sprintf(name, "fs_water%d.anm", eRandStep() % 2 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", name), at, 1.0f);
    } else if (flags & 0x780000) {
        if (flags & 0x400000)
            sprintf(name, "foly_plate%d.anm", eRandStep() % 5 + 1);
        else if (flags & 0x200000)
            sprintf(name, "foly_chainmail%d.anm", eRandStep() % 5 + 1);
        else if (flags & 0x100000)
            sprintf(name, "foly_leather%d.anm", eRandStep() % 5 + 1);
        else
            sprintf(name, "foly_cloth%d.anm", eRandStep() % 4 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", name), at, 1.0f);
    }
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

extern char objectVisCount;
extern Point3 objectVisPoints[];
Creature *DLG_GetDialogCreature();

// Collects the points the objects' visibility is judged from: the creature in dialog, else every player's position (or
// the view center when the camera is not on the players and nothing network-related forbids it).
void gameSetObjectVis()
{
    if (DLG_GetDialogCreature()) {
        Creature *speaker = DLG_GetDialogCreature();
        objectVisUseCamCenter = 0;
        objectVisCount = 1;
        objectVisPoints[0] = speaker->pos;
        return;
    }
    int free = gameCam->f34 != 1;
    if (netNetworkMode) {
        if (cutMode)
            objectVisUseCamCenter = free;
        else
            objectVisUseCamCenter = 0;
    } else
        objectVisUseCamCenter = free;
    objectVisCount = 0;
    for (int i = 0; i < nmPlayers; i++) {
        Creature *c = player[i].creature;
        if (c)
            objectVisPoints[objectVisCount++] = c->pos;
    }
}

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
// Draft, 48/51 aligned (46 identical, same size): retail keeps the stores in source order (startEntranceName, objectDrawEnable,
// the level names, lighting, flags...), ours lets the scheduler move them around (the char-array stores don't alias each other
// here). This order (the order a permuter run found, score 35) gets all but four stores: retail has recallInhibit, cheatOn,
// gameNoDraw, hudNoDraw in a row, then levelName[0x51], and gameOver in the delay slot of MC_NewGame.
// Starts a new game's state: the level names and the display flags are reset and every subsystem is cleared.
void gameResetGameState()
{
    strcpy(startEntranceName, "");
    gameNoDraw = 0;
    hudNoDraw = 0;
    gameRecallInhibit = 0;
    floorDrawEnable = 1;
    objectDrawEnable = 1;
    gameOver = 0;
    engineCurrentLevelName[0] = 0;
    levelName[0x51] = 0;
    levelName[0xF2] = 0;
    cheatOn = 0;
    gamePlayerLightAttenuate = 1.0f;
    gameAutoMapMode = 2;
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

extern int shopActiveFrame;
extern int bossMeterCurrent;
extern int bossMeterMax;
extern int bossMeterAlpha;
extern int coreClearColor;
extern char gameHidePlayers;
extern char recallOn;
extern char helpMessageOn;
extern char multiHelpMessageOn[4];
extern char particlesPaused;
extern const char D_0046C570[];         // "gameclear\n"
extern const char D_00484CE0[];         // "game.cc"
void _listCheckAllIntegrity(const char *file, int line);
void memCheckHeapReal(const char *file, int line);
void _engineCheckStack(const char *file, int line);
void hudFinishGold(void);
void hudClearInfoMessage(void);
void cutClear(void);
void worldSetFarClip(float far);
void floorClear(void);
void cdClear(void);
void P_Clear(void);
void objectClear(void);
void drawListClear(void);
void worldReset(_worldHeader *w);
void worldClear(void);
void lightClear(void);
void textureClear(void);
void fxClear(void);
void gameLineClear(void);
void worldAllocateWaterPatches(int n);
void lumpClear(int n);
void inventoryReset(void);
void scriptClear(void);
void DLG_Clear(void);
void jumpGateClear(void);
void padClear(void);
void playerClearSpellEffect(void);
void blockAllocInit(void);
extern "C" void scePrintf(const char *fmt, ...);

#ifdef NONMATCHING
// Draft, 122/132 aligned (same size): the calls and their order are retail's; ours schedules the death timer stores a little
// earlier, uses an index register for the byte loop where retail walks a pointer, and has the 240 constant in the other
// register.
// Tears the game down between levels (`full`: also the water patches and the lump memory): every subsystem is cleared and
// the integrity checks of the lists, the heap and the stack are run along the way.
void gameClear(int full)
{
    scePrintf(D_0046C570);
    _listCheckAllIntegrity(D_00484CE0, 0x1B4);
    memCheckHeapReal(D_00484CE0, 0x1B5);
    _engineCheckStack(D_00484CE0, 0x1B6);
    memCheckHeapReal(D_00484CE0, 0x1B9);
    _engineCheckStack(D_00484CE0, 0x1BA);
    hudFinishGold();
    hudClearInfoMessage();
    shopActiveFrame = -10000;
    cutClear();
    gameRecallInhibit = 0;
    bossMeterCurrent = 0;
    bossMeterMax = 0;
    bossMeterAlpha = 0;
    gameCameraShake = 0;
    gameShowEnemiesInMap = 0;
    coreClearColor = 0x80000000;
    gameDeathTimer = 240;
    for (int i = 3; i >= 0; i--)
        gameDeathTimerSingle[i] = 240;
    gameHidePlayers = 0;
    worldSetFarClip(1800.0f);
    recallOn = 0;
    helpMessageOn = 0;
    lastNmLocalPlayersAlive = 0;
    localNmPlayersAlive = 0;
    for (int i = 3; i >= 0; i--)
        multiHelpMessageOn[i] = 0;
    floorClear();
    cdClear();
    P_Clear();
    _listCheckAllIntegrity(D_00484CE0, 0x1DE);
    objectClear();
    _listCheckAllIntegrity(D_00484CE0, 0x1E0);
    drawListClear();
    P_Clear();
    if (world)
        worldReset(world);
    worldClear();
    lightClear();
    textureClear();
    fxClear();
    gameLineClear();
    if (full) {
        worldAllocateWaterPatches(0);
        lumpClear(0);
    }
    inventoryReset();
    scriptClear();
    DLG_Clear();
    jumpGateClear();
    padClear();
    particlesPaused = 0;
    gamePause = 0;
    playerClearSpellEffect();
    world = 0;
    _listCheckAllIntegrity(D_00484CE0, 0x247);
    _engineCheckStack(D_00484CE0, 0x248);
    blockAllocInit();
}
#endif

// loadPlayerLumps' function-local statics: the lump of each armour texture set (the normal and the low-detail one).
extern char *playerLumpName[10] asm("playerLumpName.1068");
extern char *playerLowLumpName[10] asm("playerLowLumpName.1069");
extern char *racePrefix[10];
extern const char D_0046C660[];         // "select.lmp"
extern const char D_0046C670[];         // "select2.lmp"
extern const char D_0046C680[];         // "%s_hair%da.vif"
extern const char D_0046C690[];         // "%s_hair%d%c.tex"
extern const char D_0046C6A0[];         // "%s_beard%da.vif"
extern const char D_0046C6B0[];         // "%s_beard%d%c.tex"
extern const char D_0046C6C8[];         // "%s_bodyv1.vif"
extern const char D_0046C6D8[];         // "%s_bodyv%d.tex"
void lumpRename(char *from, char *to);
void lumpLock(int n);
void *lumpPartialLoad(char *lumpName, char *name);
void playerAllocateArmorCache(int p, int race);
void playerDeallocateArmorCaches(void);
int MC_GetAsyncMode(void);

#ifdef NONMATCHING
// Draft, 226/263 identical, same size (aligned 237). Left: retail walks one pointer per player that starts at player + 0x50 (its
// reads are 4(p) = texIndex and -45(p) = look3) where ours walks `g` from player + 0 (84(g), 35(g)); and the first loops swap
// a1/a2 for the player count. The hair and beard blocks index `player[i]` (retail re-derives the address there), the rest
// uses the walking pointer. Tried: g = &player[i] per iteration (i, offset both spilled), one `look` pointer into the player.
// Loads the armour texture sets the players wear (nothing to do while the loaded ones already cover every player and
// the memory card is busy): per player the set's lump, then the hair, beard and body models and textures of the look
// (a look that fails to load is reset to -1), and the armour cache of the player. The looks are signed bytes here.
int loadPlayerLumps(void)
{
    int used[10];
    char name[0xA0];
    char buf[0x40];
    for (int i = 0; i < 10; i++) {
        if (playerLumpName[i] && lumpQuery(playerLumpName[i]))
            used[i] = 1;
        else
            used[i] = 0;
    }
    for (int i = 0; i < nmPlayers; i++)
        used[player[i].texIndex]--;
    int unused = 1;
    for (int i = 0; i < 10; i++) {
        if (used[i])
            unused = 0;
    }
    if (!playerCheckArmorCacheRaces())
        unused = 0;
    if (unused) {
        if (MC_GetAsyncMode() != 7)
            return 0;
    }
    lumpClear(5);
    playerDeallocateArmorCaches();
    playerInitArmorCache();
    PlayerGold *g = player;
    for (int i = 0; i < nmPlayers; g++) {
        strcpy(name, playerLumpName[g->texIndex]);
        if (nmPlayers >= 3 || coreForceSmallCharacters)
            strcpy(name, playerLowLumpName[g->texIndex]);
        char *lump = (char *)D_0046C660;
        lumpLoad(name);
        lumpRename(name, playerLumpName[g->texIndex]);
        if (nmPlayers >= 2 || coreForceSmallCharacters)
            lump = (char *)D_0046C670;
        if ((signed char)player[i].look0 != -1) {
            sprintf(buf, D_0046C680, racePrefix[player[i].texIndex], (signed char)player[i].look0 + 1);
            void *model = lumpPartialLoad(lump, buf);
            sprintf(buf, D_0046C690, racePrefix[player[i].texIndex], (signed char)player[i].look0 + 1,
                    (signed char)player[i].look1 + 'a');
            void *tex = lumpPartialLoad(lump, buf);
            if (!model || !tex)
                player[i].look0 = -1;
        }
        if ((signed char)player[i].look2 != -1) {
            sprintf(buf, D_0046C6A0, racePrefix[player[i].texIndex], (signed char)player[i].look2 + 1);
            void *model = lumpPartialLoad(lump, buf);
            sprintf(buf, D_0046C6B0, racePrefix[player[i].texIndex], (signed char)player[i].look2 + 1,
                    (signed char)player[i].look1 + 'a');
            void *tex = lumpPartialLoad(lump, buf);
            if (!model || !tex)
                player[i].look2 = -1;
        }
        sprintf(buf, D_0046C6C8, racePrefix[g->texIndex]);
        lumpPartialLoad(lump, buf);
        sprintf(buf, D_0046C6D8, racePrefix[g->texIndex], (signed char)g->look3 + 1);
        lumpPartialLoad(lump, buf);
        playerAllocateArmorCache(i++, g->texIndex);
    }
    lumpLock(5);
    return 1;
}
#endif

extern int attackButton[4], spellButton1[4], spellButton2[4], actionButton[4], automapButton[4], blockButton[4],
    healthPotionButton[4], energyPotionButton[4], weaponToggleButton[4];
extern char netNetworkMode;
void MC_SaveConfig(void);

#ifdef NONMATCHING
// Draft, 132/298 aligned, same size (0x4a8): the structure is retail's (the options are loaded once and kept for the copy, the
// counter bumps are movn/branch like retail's); left are the `changed` register (s0, retail s5), the order the globals are
// loaded in, and the button loops, where retail walks one pointer based at the last field of the set (-0x20(p) .. 0(p), p =
// config + 0x54) and ours at the first (reordering the comparisons did not move it).
// Compares the options in force with MC_GameConfig (the card's copy) and counts how many differ; with `noSave` clear
// the changed ones are copied into the config and the card is written when anything changed or `force` is set. Returns the
// number of differing options.
int gameMaybeSaveConfig(int force, int noSave)
{
    int changed = 0;
    if (MC_GameConfig.sfxVolume != soundSfxVolume)
        changed++;
    if (MC_GameConfig.musicVolume != soundMusicVolume)
        changed++;
    if (MC_GameConfig.stereo != soundStereoEnable)
        changed++;
    if (MC_GameConfig.bloodLevel != g_BloodLevel)
        changed++;
    if (MC_GameConfig.brightness != engineBrightnessCorrection)
        changed++;
    if (MC_GameConfig.vibration != padVibrationEnable)
        changed++;
    if (MC_GameConfig.dialogText != DLG_ShowDialogText)
        changed++;
    if (MC_GameConfig.subtitles != subtitlesOn)
        changed++;
    if (MC_GameConfig.damageDisplay != damageDisplayOn)
        changed++;
    if (MC_GameConfig.multiPlayerMarkers != gameMultiPlayerMarkersOn)
        changed++;
    if (MC_GameConfig.combatCamera != gameCombatCamera)
        changed++;
    if (MC_GameConfig.reverseCameraYaw != gameReverseCameraYaw)
        changed++;
    if (MC_GameConfig.chat != chatOn)
        changed++;
    if (MC_GameConfig.commRecord != commRecord)
        changed++;
    if (MC_GameConfig.commThresh != commThresh)
        changed++;
    if (MC_GameConfig.commPlayback != commPlayback)
        changed++;
    if (MC_GameConfig.commEcho != commEcho)
        changed++;
    if (MC_GameConfig.commEnable != commEnable)
        changed++;
    if (!netNetworkMode) {
        for (int i = 0; i < 4; i++) {
            ButtonSet *b = &MC_GameConfig.buttons[i];
            if (attackButton[i] != b->attack)
                changed++;
            if (spellButton1[i] != b->spell1)
                changed++;
            if (spellButton2[i] != b->spell2)
                changed++;
            if (actionButton[i] != b->action)
                changed++;
            if (automapButton[i] != b->automap)
                changed++;
            if (blockButton[i] != b->block)
                changed++;
            if (healthPotionButton[i] != b->healthPotion)
                changed++;
            if (energyPotionButton[i] != b->energyPotion)
                changed++;
            if (weaponToggleButton[i] != b->weaponToggle)
                changed++;
        }
    }
    if (!noSave) {
        if (changed) {
            MC_GameConfig.sfxVolume = soundSfxVolume;
            MC_GameConfig.musicVolume = soundMusicVolume;
            MC_GameConfig.stereo = soundStereoEnable;
            MC_GameConfig.brightness = engineBrightnessCorrection;
            MC_GameConfig.bloodLevel = g_BloodLevel;
            MC_GameConfig.vibration = padVibrationEnable;
            MC_GameConfig.dialogText = DLG_ShowDialogText;
            MC_GameConfig.subtitles = subtitlesOn;
            MC_GameConfig.chat = chatOn;
            MC_GameConfig.damageDisplay = damageDisplayOn;
            MC_GameConfig.commRecord = commRecord;
            MC_GameConfig.commThresh = commThresh;
            MC_GameConfig.commPlayback = commPlayback;
            MC_GameConfig.commEcho = commEcho;
            MC_GameConfig.commEnable = commEnable;
            MC_GameConfig.multiPlayerMarkers = gameMultiPlayerMarkersOn;
            MC_GameConfig.combatCamera = gameCombatCamera;
            MC_GameConfig.reverseCameraYaw = gameReverseCameraYaw;
            for (int i = 0; i < 4; i++) {
                ButtonSet *b = &MC_GameConfig.buttons[i];
                b->attack = attackButton[i];
                b->spell1 = spellButton1[i];
                b->spell2 = spellButton2[i];
                b->action = actionButton[i];
                b->automap = automapButton[i];
                b->block = blockButton[i];
                b->healthPotion = healthPotionButton[i];
                b->energyPotion = energyPotionButton[i];
                b->weaponToggle = weaponToggleButton[i];
            }
        }
        if (changed || force)
            MC_SaveConfig();
    }
    return changed;
}
#endif

extern char controlStyle;
void soundUpdateMusicVolume(void);

#ifdef NONMATCHING
// Draft, 66/105 aligned (0x19c vs 0x1a4): the logic and the order of each global/field store pair is retail's (known from its
// stores), but ours schedules the later stores (the field copies of the voice chat values, the blood level...) up among
// the first ones where retail keeps source order, and the button loop is entered differently.
// Resets the options to their defaults (`player` -1: all of them, with the sound and display options) and the button
// bindings of the player (or of all of them) to the layout of the control style.
void gameSetDefaultGameConfig(int which)
{
    if (which == -1) {
        soundSfxVolume = MC_GameConfig.sfxVolume = 0.5f;
        soundMusicVolume = MC_GameConfig.musicVolume = 0.5f;
        soundUpdateMusicVolume();
        commRecord = 0.8f;
        commThresh = 0.25f;
        commPlayback = 0.5f;
        commEnable = MC_GameConfig.commEnable = 1;
        MC_GameConfig.dialogText = DLG_ShowDialogText = 1;
        MC_GameConfig.subtitles = subtitlesOn = 1;
        MC_GameConfig.damageDisplay = damageDisplayOn = 1;
        soundStereoEnable = MC_GameConfig.stereo = 1;
        padVibrationEnable = MC_GameConfig.vibration = 1;
        g_BloodLevel = MC_GameConfig.bloodLevel = 0;
        engineBrightnessCorrection = MC_GameConfig.brightness = 0.5f;
        gameMultiPlayerMarkersOn = MC_GameConfig.multiPlayerMarkers = 1;
        gameReverseCameraYaw = MC_GameConfig.reverseCameraYaw = 0;
        gameCombatCamera = MC_GameConfig.combatCamera = 1;
        chatOn = MC_GameConfig.chat = 1;
        MC_GameConfig.f00 = 0;
        MC_GameConfig.commRecord = 0.8f;
        MC_GameConfig.commThresh = 0.25f;
        MC_GameConfig.commPlayback = 0.5f;
        MC_GameConfig.commEcho = 0;
        commEcho = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (which == -1 || i == which) {
            ButtonSet *b = &MC_GameConfig.buttons[i];
            if (controlStyle == 1) {
                b->energyPotion = 1;
                b->attack = 0x40;
                b->spell1 = 0x20;
                b->spell2 = 0x10;
            } else if (controlStyle == 0) {
                b->energyPotion = 1;
                b->attack = 0x20;
                b->spell1 = 0x10;
                b->spell2 = 0x40;
            } else
                continue;
            b->action = 0x80;
            b->automap = 0x400;
            b->block = 8;
            b->healthPotion = 2;
            b->weaponToggle = 4;
        }
    }
}
#endif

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

#ifdef NONMATCHING
// Draft, 103/152 aligned (same frame, 0x25c vs 0x268: the registers of the arguments are held in another order and the loop
// reloads the list through a pointer in retail). Hurts everything within `radius` of `center` (a box search, then a cheap octagon distance
// dx + dy - min(dx, dy) / 3 less the object's own radius): the damage is `damage` out to `inner` and falls off to nothing at
// `radius` (never below `minDamage`, never above `damage`); `hurtKind` is passed on, bit 27 of it restricts the hurt to the
// players' friends (creatures whose +0xAC is 0x10) and `ignoreMask` is a set of object flags that are spared.
void gameRadialDamage(GameObject *src, Point3 center, int damage, float inner, float radius, int hurtKind, int minDamage,
                      int ignoreMask)
{
    GameObject *found[0x80];
    Point3 lo(center.x - radius, center.y - radius, center.z - radius);
    Point3 hi(center.x + radius, center.y + radius, center.z + radius);
    objectFindInBox(lo, hi, found, 0x80);
    float scale = 100.0f;
    float span = radius - inner;
    if (span > 1.0f)
        scale = (float)damage / span;
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (o->flags & 0x20) {
            if ((hurtKind & 0x8000000) && *((char *)o + 0xAC) != 0x10)
                continue;
        } else if (hurtKind & 0x8000000)
            continue;
        if (o == src || (o->flags & ignoreMask))
            continue;
        float dx = fabsf(o->pos.x - center.x);
        float dy = fabsf(o->pos.y - center.y);
        float lesser = dx < dy ? dx : dy;
        float dist = dx + dy - lesser * 0.333f - o->radius;
        if (radius <= dist)
            continue;
        float hurt = (radius - dist) * scale;
        if (hurt < (float)minDamage)
            hurt = (float)minDamage;
        if (hurt > (float)damage)
            hurt = (float)damage;
        o->msg_hurt((float)(int)hurt, src, hurtKind);
    }
}
#endif

extern int gameNetReplicateQuestItems;      // set while the quest items of a net game are being copied to the peers

extern const char D_00484EB0[];         // "camera"
extern const char D_0046C9A0[];         // "drawWorld"
extern const char D_0046C530[];         // "globsnd.lmp"
extern int dropButton, infoButton, dropButtonFontChar, infoButtonFontChar, padAcceptButton, padBackButton, equipButton,
    equipButtonFontChar;
extern int attackButton[4], spellButton1[4], spellButton2[4], actionButton[4], automapButton[4], blockButton[4],
    healthPotionButton[4], energyPotionButton[4], weaponToggleButton[4];
void gameCameraTask(void);
void helpMessageInit(void);
void animSetSpecialSoundHandler(void (*handler)(int, Point3));
void worldSetLightHaloTexture(_texture *t);

#ifdef NONMATCHING
// Draft, 141/181 aligned, same size: retail's per-player button copy keeps its induction pointer at the weaponToggle field
// (offsets -0x20..0 from it, ours picks the energy potion entry), the two register-numbering swaps of the control style blocks
// and the order of the last four option stores (retail: bloodLevel last but one). Starts the game: the camera and world drawing tasks, the button layout of the control style for the
// menus, the players' bindings and the options from the memory card configuration, the global sound lump, and the help
// messages, the game state and the animation sound hook are reset.
void gameInit(void)
{
    engineAddTask(gameCameraTask, 0xB, (char *)D_00484EB0, 0);
    engineAddTask(gameDrawWorld, 0x1E, (char *)D_0046C9A0, 1);
    if (controlStyle == 1) {
        dropButton = 0x10;
        infoButton = 0x80;
        dropButtonFontChar = 0x7C;
        infoButtonFontChar = 0x7D;
        padAcceptButtonFontChar = 0x7E;
        padBackButtonFontChar = 0x7B;
        padAcceptButton = 0x40;
        padBackButton = 0x20;
        equipButton = 0x40;
        equipButtonFontChar = 0x7E;
    } else if (controlStyle == 0) {
        dropButton = 0x80;
        dropButtonFontChar = 0x7C;
        padAcceptButtonFontChar = 0x7B;
        padBackButtonFontChar = 0x7E;
        padAcceptButton = 0x20;
        padBackButton = 0x140;
        equipButton = 0x20;
        equipButtonFontChar = 0x7B;
    }
    for (int i = 0; i < 4; i++) {
        weaponToggleButton[i] = MC_GameConfig.buttons[i].weaponToggle;
        attackButton[i] = MC_GameConfig.buttons[i].attack;
        spellButton1[i] = MC_GameConfig.buttons[i].spell1;
        spellButton2[i] = MC_GameConfig.buttons[i].spell2;
        actionButton[i] = MC_GameConfig.buttons[i].action;
        automapButton[i] = MC_GameConfig.buttons[i].automap;
        blockButton[i] = MC_GameConfig.buttons[i].block;
        healthPotionButton[i] = MC_GameConfig.buttons[i].healthPotion;
        energyPotionButton[i] = MC_GameConfig.buttons[i].energyPotion;
    }
    soundSfxVolume = MC_GameConfig.sfxVolume;
    soundMusicVolume = MC_GameConfig.musicVolume;
    soundUpdateMusicVolume();
    commEcho = MC_GameConfig.commEcho;
    soundStereoEnable = MC_GameConfig.stereo;
    engineBrightnessCorrection = MC_GameConfig.brightness;
    padVibrationEnable = MC_GameConfig.vibration;
    DLG_ShowDialogText = MC_GameConfig.dialogText;
    subtitlesOn = MC_GameConfig.subtitles;
    damageDisplayOn = MC_GameConfig.damageDisplay;
    gameMultiPlayerMarkersOn = MC_GameConfig.multiPlayerMarkers;
    gameReverseCameraYaw = MC_GameConfig.reverseCameraYaw;
    gameCombatCamera = MC_GameConfig.combatCamera;
    chatOn = MC_GameConfig.chat;
    commRecord = MC_GameConfig.commRecord;
    commThresh = MC_GameConfig.commThresh;
    commPlayback = MC_GameConfig.commPlayback;
    commEnable = MC_GameConfig.commEnable;
    g_BloodLevel = MC_GameConfig.bloodLevel;
    lumpLoad((char *)D_0046C530);
    helpMessageInit();
    gameResetGameState();
    animSetSpecialSoundHandler(specialSoundHandler);
    worldSetLightHaloTexture(haloTexture2);
}
#endif

extern Point3 gameFlatCollidePoints[];      // the four sides of the view frustum, as points and normals on the ground
extern Point3 gameFlatCollideNormals[];

#ifdef NONMATCHING
// Draft, 9/77 aligned (0x12c vs 0x144; retail steps the frustum and normal pointers and indexes the points by an offset, reads
// the normal's z back from memory after `sw zero` where this forwards the constant, and keeps the first Point3 temporary
// through a pointer). Builds the flat collision planes of the view for the camera at worldCameraPos looking at a point at the
// height of `eye`: each of the four side planes of the frustum becomes its horizontal normal and the point where it meets the
// eye's height, pushed 60 units out.
void gameBuildCollisionPlanes(Point3 *eye)
{
    FrustumPlane *f = worldFrustum;
    Point3 *n = gameFlatCollideNormals;
    Point3 *at = gameFlatCollidePoints;
    for (int i = 0; i < 4; i++, f++, n++, at++) {
        float inv = 1.0f / sqrtf(f->a * f->a + f->b * f->b);
        float nx = f->a * inv;
        float ny = f->b * inv;
        n->x = nx;
        n->y = ny;
        n->z = 0;
        float k = (worldCameraPos.z - eye->z) * (f->c / sqrtf(1.0f - f->c * f->c));
        Point3 off, pt, push;
        off.x = nx * k;
        off.y = ny * k;
        off.z = n->z;
        pt.x = worldCameraPos.x + off.x;
        pt.y = worldCameraPos.y + off.y;
        pt.z = worldCameraPos.z;
        *at = pt;
        push.x = nx * 60.0f;
        push.y = ny * 60.0f;
        push.z = n->z;
        at->x += push.x;
        at->y += push.y;
    }
}
#endif

// Boots the game: the one camera is made (its constructor runs the first time through), the skill ramps are built and no quest
// items are being replicated.
void gameBoot(void)
{
    static Camera c;
    gameCam = &c;
    gameInitSkillRamps();
    gameNetReplicateQuestItems = 0;
}
