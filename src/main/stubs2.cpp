// More one-line accessors (Camera, Vehicle, ...); they move into their units as those are decompiled.

#include "select.h"

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class Camera {
public:
    char pad00[0x18];
    Point3 lastTarget;          // 0x18
    char pad24[0x34 - 0x24];
    int mode;                   // 0x34
    char pad38[0x54 - 0x38];
    int toggle;                 // 0x54
    char pad58[0x68 - 0x58];
    short yaw;                  // 0x68
    short pitch;                // 0x6A
    short pitchAtLevel[16];     // 0x6C
    float zoomDistance;         // 0x8C
    char pad90[0xA4 - 0x90];
    float maxHeight;            // 0xA4
    char padA8[0xC8 - 0xA8];
    float playerScale;          // 0xC8
    char padCC[0x161 - 0xCC];
    char targetNum;             // 0x161
    char pad162[0x16C - 0x162];
    char noTargetUpdates;       // 0x16C
    char cutWasActive;          // 0x16D

    void SetMode(int mode);
    void SetCutWasActive();
    void SetPitchAtLevel(int level, int p);
    Point3 GetLastTarget();
    void GetSaveFootPrint();
    void Save(char *buf);
    void SetYaw(int v);
    void SetPitch(int v);
    void SetMaxHeight(float v);
    void SetNoTargetUpdates(int v);
    int GetYaw();
    int GetPitch();
    float GetZoomDistance();
    int GetToggle();
    int GetMode();
    int GetTargetNum();
    void playerCountChanged();
};

void Camera::playerCountChanged() { playerScale = 1.0f; }

void Camera::SetCutWasActive() { cutWasActive = 5; }

void Camera::SetPitchAtLevel(int level, int p)
{
    pitchAtLevel[level] = p;
    if (level == toggle)
        pitch = p;
}

Point3 Camera::GetLastTarget() { return lastTarget; }

void Camera::GetSaveFootPrint()
{
    char buf[0x4000];
    Save(buf);
}

void Camera::SetYaw(int v) { yaw = v; }
void Camera::SetPitch(int v) { pitch = v; }
void Camera::SetMaxHeight(float v) { maxHeight = v; }
void Camera::SetNoTargetUpdates(int v) { noTargetUpdates = v; }
int Camera::GetYaw() { return yaw; }
int Camera::GetPitch() { return pitch; }
float Camera::GetZoomDistance() { return zoomDistance; }
int Camera::GetToggle() { return toggle; }
int Camera::GetMode() { return mode; }
int Camera::GetTargetNum() { return targetNum; }

class FireBomblet {
public:
    char pad000[0x9C];
    char hold;                  // 0x9C
    char pad9D[0xAC - 0x9D];
    int owner;                  // 0xAC

    void detach();
    void setHold(int v);
};

void FireBomblet::detach() { owner = 0; }
void FireBomblet::setHold(int v) { hold = v; }

class LavaTractor {
public:
    void eventCollisionGround();
};

void LavaTractor::eventCollisionGround() {}

extern int playerSelRunning;
extern int jumping;
extern int engineDisplayDisable;
extern int musicTimer_004866C4;
extern short infoMessageTimer;
extern int asyncMode;
extern int curAct;
extern int progress;

void skirmishInit() {}
void randomMonsters(char *name, int count, float a, float b) {}
void skirmishHeartBeat() {}
void engineSetDisplayDisable(int v) { engineDisplayDisable = v; }
void enginePushBorderColor(unsigned color) {}
void enginePopBorderColor() {}
void coreSetMusicTimer(int v) { musicTimer_004866C4 = v; }
int CopyValues() { return 1; }
int ReportTweekValues() { return 1; }
void soundLoadSRS(char *name) {}
void playerDrawTargettingLine(int player) {}
void playerPrintPaperDoll(int player) {}
void hudClearInfoMessage() { infoMessageTimer = 0; }
void netWaitCallBack(unsigned char *buf, int n) {}
int MC_GetAsyncMode() { return asyncMode; }
int MC_GetCurAct() { return curAct; }
void startProgress() { progress = 0; }
void _shopCheck(int item) {}
void shopInit() {}
int shopNumItemsInGrid(int a, int b, int c) { return 0; }

void gameLineDebugDraw() {}
int getSummaryGapWrap() { return 0x29; }
int playerSelectionRunning() { return playerSelRunning; }
void init();
void playerSelectionSetup() { init(); }

extern int curPlayer;
extern int selectMode;
extern int lockAlpha;
extern int flareAlpha_00486D3C;
extern float delta;
void initPosition(int, int);

struct LookObj {
    char pad00[0x10];
    Point3 pos;
    char pad1c[0x38 - 0x1C];
    short heading;
    char pad3a[0x420 - 0x3A];
    void *bodyVif;              // 0x420
    void *bodyTex;              // 0x424
};
extern Point3 worldCameraPos;
extern LookObj *targetObjs[];
int iatan2(float y, float x);

void npcLookAtCamera()
{
    for (int i = 0; i < 10; i++) {
        LookObj *o = targetObjs[i];
        Point3 d;
        Point3 *q = &o->pos;
        d.x = q->x - worldCameraPos.x;
        d.y = q->y - worldCameraPos.y;
        d.z = q->z - worldCameraPos.z;
        o->heading = -0x4000 - iatan2(d.x, d.y);
    }
}

extern "C" char *strcpy(char *, const char *);
extern char playerSelectSoundLump[];    // the lump of the voices, by language
extern char firstTime_00486D88;
extern char language;
extern Camera *gameCam;
void hudResetFadeScreen(int a);
int hudFadeScreen(int a);
void *lumpLoad(char *name);
void lightPushSceneLights(Point3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void playerSelectionTask();

void playerSelectionStart()
{
    firstTime_00486D88 = 1;
    hudResetFadeScreen(1);
    hudFadeScreen(0);
    gameCam->SetMode(0);
    Point3 dir(0.0f, 0.0f, -1.0f);
    lightPushSceneLights(dir, 0x80, 0, 0, 0x80, 0, 0, 0, 0, 0x80);
    lumpLoad("interfac.lmp");
    if (language == 3)
        strcpy(playerSelectSoundLump, "sel_fr.lmp");
    else if (language == 4)
        strcpy(playerSelectSoundLump, "sel_ge.lmp");
    else
        strcpy(playerSelectSoundLump, "sel_en.lmp");
    lumpLoad(playerSelectSoundLump);
    engineAddTask(playerSelectionTask, 9, "playerSelection", 1);
    playerSelRunning = 1;
}

extern Point3 startPos;
extern Point3 endPos;
extern int jumpGateTime;

// Starts a jump: it begins at the camera and ends 90 above the camera's last target.
void initJumpEffect()
{
    Point3 r;
    Point3 *dst = &endPos;
    Point3 *o;
    startPos = worldCameraPos;
    jumpGateTime = 0;
    Point3 out = gameCam->GetLastTarget();
    Point3 *p = &out;
    Point3 off;
    o = &off;
    o->y = o->x = 0.0f;
    o->z = 90.0f;
    r.x = p->x + o->x;
    r.y = p->y;
    r.z = p->z + o->z;
    *dst = r;
}

extern int nameGridCount;
extern int nameGridW;
extern unsigned char fontGrid[];

void initNamePad()
{
    // the letters with accents, offered after the plain ones and the digits (Latin-1: A, A, E, E, O, O, U, sharp s, then the small ones)
    unsigned char extras[] = "\301\304\310\311\323\326\334\337\340\341\342\344\347\350\351\352\354\355\357\361\362\363\364\366\371\372\373\374";
    nameGridCount = 0;
    for (int i = 0; i < 26; i++)
        fontGrid[nameGridCount++] = 'a' + i;
    for (int j = 0; j < 10; j++)
        fontGrid[nameGridCount++] = '0' + j;
    int k = 0;
    if (extras[0]) {
        do {
            fontGrid[nameGridCount++] = extras[k];
            k++;
        } while (extras[k]);
    }
    nameGridW = 10;
}

extern float lightInfo[];

void initLightInfo()
{
    // ten lights of eight numbers; retail's table has room for two more
    float tmp[96] = {
        345.0f, 320.0f, 61.0f, 71.0f, 44.0f, 20.0f, 20.0f, 33.0f,
        -508.0f, 168.0f, 74.0f, 74.0f, 72.0f, 30.0f, 30.0f, 30.0f,
        336.0f, 9.0f, 84.0f, 99.0f, 72.0f, 21.0f, 20.0f, 23.0f,
        335.0f, 5.0f, 57.0f, 69.0f, 57.0f, 30.0f, 33.0f, 33.0f,
        342.0f, 16.0f, 63.0f, 66.0f, 66.0f, 29.0f, 30.0f, 30.0f,
        309.0f, 14.0f, 92.0f, 95.0f, 87.0f, 31.0f, 32.0f, 31.0f,
        334.0f, 319.0f, 90.0f, 90.0f, 90.0f, 28.0f, 30.0f, 32.0f,
        315.0f, -26.0f, 89.0f, 89.0f, 89.0f, 31.0f, 30.0f, 30.0f,
        317.0f, -36.0f, 85.0f, 85.0f, 85.0f, 35.0f, 35.0f, 35.0f,
        -27.0f, -37.0f, 91.0f, 90.0f, 90.0f, 30.0f, 31.0f, 23.0f,
    };
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 8; j++)
            lightInfo[i * 8 + j] = tmp[i * 8 + j];
}

extern char hairStyleSetting[];
extern char hairColorSetting[];
extern char beardSetting[];
extern char skinSetting[];
extern char *npcLumpName;
void *lumpFindResource(char *lump, char *name);
extern "C" int sprintf(char *buf, const char *fmt, ...);

// 78/97 aligned, 0x10 bytes short: retail duplicates the tail per branch, branch layout of the delta tests differs.
int changeSkin(int who, int delta)
{
    char name[0x40];
    int changed = 0;
    if (delta == 0) {
        skinSetting[who] = 0;
    } else if (delta > 0 && skinSetting[who] < targets[who].skins - 1) {
        skinSetting[who] += delta;
        changed = 1;
    } else if (delta < 0 && skinSetting[who] > 0) {
        skinSetting[who] += delta;
        changed = 1;
    }
    sprintf(name, "%s_bodyv1.vif", targets[who].name);
    targetObjs[who]->bodyVif = lumpFindResource(npcLumpName, name);
    sprintf(name, "%s_bodyv%d.tex", targets[who].name, skinSetting[who] + 1);
    targetObjs[who]->bodyTex = lumpFindResource(npcLumpName, name);
    return changed;
}

int changeBeard(int who, int delta)
{
    int none = -1;                          // the shaven face

    if (delta == 0) {
        beardSetting[who] = none;
        return 0;
    }
    if (delta > 0) {
        if (beardSetting[who] < targets[who].beards - 2) {
            beardSetting[who] += delta;
            return 1;
        }
    }
    if (delta >= 0)
        return 0;
    if (beardSetting[who] >= 0) {
        beardSetting[who] += delta;
        return 1;
    }
    return 0;
}

int changeHairColor(int who, int delta)
{
    if (delta == 0) {
        hairColorSetting[who] = 0;
        return 0;
    }
    int hi = targets[who].hairColors - 1;
    if (delta > 0) {
        if (hairColorSetting[who] < hi) {
            hairColorSetting[who] += delta;
            return 1;
        }
    }
    if (delta >= 0)
        return 0;
    if (hairColorSetting[who] > 0) {
        hairColorSetting[who] += delta;
        return 1;
    }
    return 0;
}

int changeHairStyle(int who, int delta)
{
    if (delta == 0) {
        hairStyleSetting[who] = 0;
        return 0;
    }
    int lo = 0;
    int hi;
    hi = targets[who].hairs - 1;
    if (targets[who].bald != 0) {
        hi = targets[who].hairs - 2;
        lo = -1;
    }
    if (delta > 0) {
        if (hairStyleSetting[who] < hi) {
            hairStyleSetting[who] += delta;
            return 1;
        }
    }
    if (delta >= 0)
        return 0;
    if (lo < hairStyleSetting[who]) {
        hairStyleSetting[who] += delta;
        return 1;
    }
    return 0;
}

void initPreSelect()
{
    delta = 0.054f;
    flareAlpha_00486D3C = 0;
    lockAlpha = 0;
    selectMode = 0;
    initPosition(0, playerSelectInfo[curPlayer].target);
}

void initPostSelect()
{
    initPosition(playerSelectInfo[curPlayer].target, 0);
    delta = 0.054f;
    selectMode = 7;
    lockAlpha = 1;
}
int jumpGateJumping() { return jumping; }

class _modelHeader;
class _texture;

// Looks up the vif and the texture of a model by its two name parts in the NPC lump; true when the vif is there.
int getVifAndTex(char *name, char *variant, _modelHeader **vif, _texture **tex)
{
    char vifName[0x80];
    char texName[0x80];
    sprintf(vifName, "%s_%s.vif", name, variant);
    sprintf(texName, "%s_%s.tex", name, variant);
    *vif = (_modelHeader *)lumpFindResource(npcLumpName, vifName);
    *tex = (_texture *)lumpFindResource(npcLumpName, texName);
    return *vif != 0;
}

extern int nameGridPos;
extern signed char showNoNamePrompt;
extern float otherHermiteTime;
void setNewGridPosition(int, int);

// Refills the first 26 grid cells with the letters and starts the name pad at its first cell.
void switchToNamePad(void)
{
    for (int i = 0; i < 26; i++)
        fontGrid[i] = 'a' + i;
    nameGridPos = -3;
    setNewGridPosition(0, 0);
    float one = 1.0f;
    showNoNamePrompt = 0;
    otherHermiteTime = one;
}
