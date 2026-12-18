// Unit main/JumpGate.
#define CAMERA_METHODS
#include "gameobject.h"
#include "net.h"

// Writes the two state bytes; returns the number of bytes written.
int JumpGate::msg_save(char *buf)
{
    unsigned char *start = (unsigned char *)buf;
    *(unsigned char *)buf++ = f4D;
    *(unsigned char *)buf++ = f4E;
    return (unsigned char *)buf - start;
}

extern signed char jumpGateDestCount;

// jumpGateLoad is in jumpgateload.cpp: it needs a memcpy prototype this file's headers conflict with.

struct JumpGateEntry {
    char name[0x20];
};
extern JumpGateEntry jumpGateEntries[];
void gameGetFullLevelName(char *buf);
int strcmp(const char *a, const char *b);
char *strcpy(char *dst, const char *src);

// Remembers the current level as a destination, once.
void jumpGateAddDestination(void)
{
    char buf[0x40];
    int i;
    gameGetFullLevelName(buf);
    for (i = 0; i < jumpGateDestCount; i++) {
        if (strcmp(jumpGateEntries[i].name, buf) == 0)
            return;
    }
    strcpy(jumpGateEntries[jumpGateDestCount++].name, buf);
}

void objectAddToRunList(GameObject *obj);

// Reads the two state bytes back; a gate that was open starts its idle animation again.
int JumpGate::msg_load(char *buf)
{
    signed char *p = (signed char *)buf;
    int a, b;
    buf++;
    a = ((signed char *)buf)[-1];
    buf++;
    ((signed char *)this)[0x4D] = a;
    b = ((signed char *)buf)[-1];
    ((signed char *)this)[0x4E] = b;
    if (b != 0) {
        lightActivate(&light);
        animAdd(&anim, (AnimationHeader *)lumpFindResource((char *)f90, "jumpgate_idle.anm"), 3);
    }
    objectAddToRunList(this);
    return (signed char *)buf - p;
}

int engineTaskActive(char *name);
extern int nmPlayersAlive;
extern int playersAlive[4];
extern char D_00476B90[], D_00476BE8[], D_00476C00[], D_00476C10[], D_00476C28[], D_00486068[];

#ifdef NONMATCHING
// NONMATCHING: 108/120 aligned, 0x1e0 vs 0x1d8: retail builds the string address straight in a0 (shared textGetString
// call after the single-destination case, C10 set in a branch-likely delay slot); here it goes through a `key` pseudo.
// The poke prompt: what the gate says when it is poked, and whether it can be used now.
int JumpGate::msg_getPokeName(unsigned short *out, int who)
{
    if (f4F == 0) {
        if (engineTaskActive(D_00476B90) == 0 &&
            (findTagString(D_00486068, 0) == 0 || scriptStart(findTagString(D_00486068, 0)) != 0)) {
            if (f4D == 0) {
                f4D = 1;
                jumpGateAddDestination();
                hudSetInfoMessage(textGetString(D_00476BE8), 180, playersAlive[who], 0);
            }
            char *key;
            int i;
            Creature *c;
            Point3 *a, *b;
            float dx, dy, dz;
            if (jumpGateDestCount == 1) {
                key = D_00476C00;
            show:
                ustrcpy(out, textGetString(key));
                return 0;
            }
            for (i = 0; i < nmPlayersAlive; i++) {
                if (i != who) {
                    c = player[playersAlive[i]].creature;
                    a = &pos;
                    b = &c->pos;
                    dx = a->x - b->x;
                    dy = a->y - b->y;
                    dz = a->z - b->z;
                    if (dx * dx + dy * dy + dz * dz > 9216.0f) {
                        key = D_00476C10;
                        goto show;
                    }
                }
            }
            ustrcpy(out, textGetString(D_00476C28));
            return 1;
        }
    }
    return 0;
}
#endif

extern Point3 jumpGatePos;
void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);

// Draws the gate and its shadow; an open gate gets a halo sprite.
void JumpGate::msg_draw()
{
    fD0 = 1;
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    _drawRecord *rec = modelDrawShadow((_modelHeader *)f15C, 0, &mat, f4D ? &anim : 0, 0);
    modelDraw((_modelHeader *)f15C, (_texture *)f160, 0, pos, &mat, f4D ? &anim : 0, -1, rec, 0);
    if (f4E)
        P_FaceSprite(jumpGatePos, 20.0f, 19000.0f, 0x64, 0x64, 0xBC, 0x40, haloTexture2, 0, 2);
}

int DLG_CheckMutex(void);
extern char netNetworkMode;
void jumpGateInit(int who, char *dest, char hidden);

// Opens the jump menu, unless a dialog is up (a network game opens it anyway).
void JumpGate::msg_poke(int who)
{
    if (DLG_CheckMutex() == 0 || netNetworkMode != 0)
        jumpGateInit(who, 0, 0);
}

extern char MC_SavingOrLoading;
extern char *hubNames[];

// Resets the destinations to the hub `hub`, unless a save is going on.
void jumpGateHubReset(int hub)
{
    if (MC_SavingOrLoading == 0) {
        jumpGateDestCount = 1;
        strcpy(jumpGateEntries[0].name, hubNames[hub]);
    }
}

#ifdef NONMATCHING
// NONMATCHING: 222/229 aligned, same size: retail loads 0x7D into a2 before the cursor math and sets up the loop registers in
// another order (s6 first); the code is otherwise the same.
extern int flareAlpha_00486D90;
extern int thisLevel;
extern int jumping;
extern signed char lastDest, curDest;
extern float cursorTime;
extern int padBackButtonFontChar, padAcceptButtonFontChar;
extern unsigned short hudFooterUni[];
extern char D_00476D00[], D_00486088[], D_00476D10[], D_00476D20[];
void textureDrawBorder(int x1, int y1, int x2, int y2, int border, unsigned int color, char *tex, int a, int b);
void fontStart(Font *f, int a, unsigned int color, int b);
unsigned int fontColor(unsigned int color, int a, int b);
void fontPrintCenteredu(int x, int y, unsigned short *s, int max);
void fontEnd(void);
float evalHermite(float t, float p0, float p1, float m0, float m1);
void rectangleDraw(int x1, int y1, int x2, int y2, int a, unsigned int color);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
void hudShowMsg(unsigned short *a, unsigned short *b, unsigned short *c, int d, int e, int f);
void doJumpEffect(int on);
extern Font *smallFont;

// Draws the destination list of the jump menu with its cursor and the button hints; also runs the jump effect.
void jumpGateTaskDraw(void)
{
    char buf[0x80];
    if (engineTaskActive(D_00476D00))
        return;
    if (flareAlpha_00486D90) {
        textureDrawBorder(0xBA, 0x7A, 0x10C, 0xC5, 6, (flareAlpha_00486D90 << 24) | 0x808080, 0, 1, 0);
        fontStart(smallFont, 6, (flareAlpha_00486D90 << 24) | 0x323C3C, -1);
        int y = 0x7A;
        for (int i = 0; i < jumpGateDestCount; i++) {
            if (i == thisLevel)
                fontColor((flareAlpha_00486D90 << 24) | 0x202020, -1, 0);
            strcpy(buf, jumpGateEntries[i].name);
            unsigned short *s = 0;
            while (strlen(buf) >= 2) {
                s = textGetString(buf);
                if (s[2] != 0x3A)
                    break;
                buf[strlen(buf) - 1] = 0;
            }
            if (!s)
                s = textGetString(jumpGateEntries[i].name);
            fontPrintCenteredu(0x140, y, s, 1000000);
            if (i == thisLevel)
                fontColor((flareAlpha_00486D90 << 24) | 0x323C3C, -1, 0);
            y += 0x15;
        }
        fontEnd();
        float from = (float)(lastDest * 21 + 0x7D);
        float to = (float)(curDest * 21 + 0x7D);
        float top = from + (to - from) * evalHermite(cursorTime, 0.0f, 1.0f, 0.5f, 0.5f);
        rectangleDraw(0xC2, (int)top, 0x1BE, (int)(top + 23.0f), 6, ((flareAlpha_00486D90 / 2) << 24) | 0x366876);
        if (curDest == thisLevel)
            usprintf(hudFooterUni, textGetString(D_00486088), (float)padBackButtonFontChar, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                     0.0f, 0.0f);
        else
            usprintf(hudFooterUni, textGetString(D_00476D10), (float)padAcceptButtonFontChar, (float)padBackButtonFontChar,
                     0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        hudShowMsg(textGetString(D_00476D20), 0, hudFooterUni, flareAlpha_00486D90, 0x131, 0xB5);
    }
    if (jumping)
        doJumpEffect(1);
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft; the jump menu's state machine (0 start, 1 fade in, 2 menu, 3 fade out, 4 start the effect, 5 the effect,
// 6 wait, 7 close). 270/301 aligned, size 0x490 vs 0x4b4 (retail is larger; branch layout in case 2 differs).
struct JgPad {
    char pad0[0xC];
    int buttons;                    // 0xC
    int edges;                      // 0x10
    char pad14[0x58 - 0x14];
};
extern JgPad pad[];
extern unsigned char jumpGateState;
extern signed char jumpGateWho;
extern char *jumpGateHurtDest;
extern float jumpGateTime;
extern int gameControlPaused, gameControlDontResetPause, gamePause;
extern char particlesPaused, hudNoDraw;
extern int padBackButton, padAcceptButton;
extern char levelName[];
extern char D_00486080[], D_00476CA8[], D_00476CC0[];
int netPlayerIsConnected(int who);
int debugStartMenuIsOn(void);
void debugClearStartMenu(void);
void netBlankController(int who, int mode);
void initJumpEffect(void);
void engineRemoveTask(void (*task)(void));

void jumpGateTaskRun(void)
{
    switch ((signed char)jumpGateState) {
    case 0: {
        char buf[0x40];
        int i;
        gameGetFullLevelName(buf);
        cursorTime = 0.0f;
        thisLevel = -1;
        curDest = 0;
        lastDest = 0;
        for (i = 0; i < jumpGateDestCount; i++) {
            if (strcmp(jumpGateEntries[i].name, buf) == 0) {
                thisLevel = i;
                break;
            }
        }
        gameControlPaused = 1;
        gameControlDontResetPause = 1;
        if (jumpGateHurtDest) {
            jumpGateState = 4;
            break;
        }
        if (!netNetworkMode) {
            particlesPaused = 1;
            gamePause = 1;
        }
        jumpGateState++;
        break;
    }
    case 1:
        if (flareAlpha_00486D90 + 8 < 0x80) {
            flareAlpha_00486D90 += 8;
        } else {
            flareAlpha_00486D90 = 0x7F;
            jumpGateState++;
        }
        break;
    case 2: {
        cursorTime += 0.0625f;
        if (cursorTime > 1.0f)
            cursorTime = 1.0f;
        if (netPlayerIsLocal(jumpGateWho) && debugStartMenuIsOn()) {
            netBlankController(jumpGateWho, 4);
            break;
        }
        if ((pad[jumpGateWho].buttons & padBackButton) || !netPlayerIsConnected(jumpGateWho)) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486080, D_00476CA8), 0, 1.0f);
            jumpGateState++;
            break;
        }
        int cur = curDest;
        if (cur != thisLevel && (pad[jumpGateWho].buttons & padAcceptButton)) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486080, D_00476CA8), 0, 1.0f);
            jumping = 1;
            jumpGateState++;
            break;
        }
        if (cur != 0 && (pad[jumpGateWho].edges & 0x101000)) {
            curDest = cur - 1;
        } else if (cur < jumpGateDestCount - 1 && (pad[jumpGateWho].edges & 0x204000)) {
            curDest = cur + 1;
        } else {
            break;
        }
        lastDest = cur;
        cursorTime = 0.0f;
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486080, D_00476CC0), 0, 1.0f);
        break;
    }
    case 3:
        if (flareAlpha_00486D90 - 16 >= 0) {
            flareAlpha_00486D90 -= 16;
        } else {
            flareAlpha_00486D90 = 0;
            gamePause = 0;
            particlesPaused = 0;
            if (jumping) {
                gameControlDontResetPause = 1;
                gameControlPaused = 1;
                debugClearStartMenu();
                jumpGateState++;
            } else {
                gameControlDontResetPause = 0;
                gameControlPaused = 0;
                netBlankController(jumpGateWho, 5);
                engineRemoveTask(jumpGateTaskRun);
                engineRemoveTask(jumpGateTaskDraw);
            }
        }
        break;
    case 4:
        initJumpEffect();
        jumpGateState++;
        break;
    case 5:
        if (jumping >= 0xB5) {
            if (jumpGateHurtDest)
                strcpy(levelName, jumpGateHurtDest);
            else
                strcpy(levelName, jumpGateEntries[curDest].name);
            levelName[0x50] = -1;
            jumpGateState++;
        } else {
            jumpGateTime += 0.0625f;
            if (jumpGateTime > 1.0f)
                jumpGateTime = 1.0f;
            jumping++;
        }
        break;
    case 6:
        jumpGateState++;
        break;
    case 7:
        gameControlPaused = 10;
        gameControlDontResetPause = 0;
        jumping = 0;
        hudNoDraw = 0;
        engineRemoveTask(jumpGateTaskRun);
        engineRemoveTask(jumpGateTaskDraw);
        break;
    }
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft of the constructor; the tag lookups, resource names and the player start scatter are all from the asm.
// 123/254 aligned, size 0x3bc vs 0x3f8: retail builds the light's Point3 temporaries and orders the stores differently.
extern char D_00476B70[], D_00486038[], D_00486040[], D_00476B80[], D_00486048[], D_00486050[], D_00486058[], D_00486060[];
extern const float D_0048239C;
namespace map {
int addIcon(Point3 *pos, int ladderUp, char *icon, int heading, char *offset, char *halfSize, char *value, char *script);
}
extern signed char gotPlayerStartThisLevel;
extern Point3 playerStartPos[];
extern short playerStartYaw[];

JumpGate::JumpGate(Point3 pos, short heading, char **tags) : GameObject(pos, 0, tags)
{
    Point3 off(0.0f, 0.0f, 84.0f);
    Point3 lp(pos.x + off.x, pos.y, pos.z + off.z);
    char vif[0x80];
    char tex[0x80];
    char *name;
    char *lump;

    ((char *)this)[0xDD] = 1;
    *(void **)((char *)this + 0x48) = 0;
    light.castsFloorLight = 0;
    light.x = lp.x;
    light.y = lp.y;
    light.z = lp.z;
    light.colG = 0x8C;
    light.colR = 0x8C;
    light.colB = 0x12C;
    light.worldCol[0] = 0x8C;
    light.worldCol[1] = 0x8C;
    light.worldCol[2] = 0x12C;
    light.worldCol[3] = -16;
    light.worldRadius = 240.0f;
    light.worldDirZ = D_0048239C;
    light.worldDirW = 0.0f;
    light.radius = 240.0f;
    light.intensity = D_0048239C;
    light.f10 = -16;
    light.mode = 0;
    lightAdd(&light);
    c28 = 0x48;
    flags |= 0x100008;
    if (!findTagInt(D_00476B70, 0))
        map::addIcon(&pos, 0, D_00486038, 0, 0, 0, 0, 0);
    this->heading = heading;
    f4D = 0;
    f4E = 0;
    f4F = findTagInt(D_00486040, 0);
    fD0 = 0;
    lightDeactivate(&light);
    objectAddToRunList(this);
    if (f4F)
        strcpy((char *)f50, D_00476B80);
    else
        strcpy((char *)f50, D_00476B90);
    name = (char *)f50;
    lump = (char *)f90;
    if (findTagString(D_00486048, 0)) {
        strcpy(name, findTagString(D_00486048, 0));
    }
    sprintf(lump, D_00486050, name);
    sprintf(vif, D_00486058, name);
    sprintf(tex, D_00486060, name);
    f15C = (GameObject *)lumpFindResource(lump, vif);
    f160 = (int)lumpFindResource(lump, tex);
    if (f4F) {
        lightActivate(&light);
        fD4 = 60.0f;
    }
    if (jumping && !jumpGateHurtDest) {
        for (int i = 0; i < nmPlayers; i++) {
            playerStartPos[i] = objectFindEmptySpot(this->pos, 0x24, 0x18, 0);
            playerStartYaw[i] = syncRand();
        }
        gotPlayerStartThisLevel = 3;
    }
}
#endif

// The 0x13C member is destroyed with FxCreatureState's destructor but is smaller than that type here, so it is called by hand.
JumpGate::~JumpGate()
{
    lightDeactivate(&light);
    ((FxCreatureState *)&f13C)->~FxCreatureState();
}

#ifdef NONMATCHING
// NONMATCHING: draft of doJumpEffect, 213/510 aligned, 0x74c vs 0x7f8: the eRand constants and zoom factor are kept in
// stack slots/$f21 in retail, and the particle and shadow loops schedule differently.
#include "player.h"
struct ParticleDef;
extern ParticleDef jumpParticleJump;
extern unsigned int eRandState;
extern char jumpHidden;
int P_StartLightning(Point3 from, Point3 to, int width, int depth, float amp, float jitter, unsigned int color);
void fxRunCreatureShock(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                        float scale, float drift, unsigned int color);
void hudLetterBox(void);
void engineSetBlur(int v);

// The jump effect: the camera spins and pulls back, and the players' particles fly to the gate (or lightning when
// the jump hurts).
void doJumpEffect(int on)
{
    hudNoDraw = 1;
    hudLetterBox();
    float zoom = 0.25f;
    if (gameCam->GetToggle() != 0) {
        zoom = 1.2f;
        if (gameCam->GetToggle() != 2)
            zoom = 1.0f;
    }
    engineSetBlur((int)(jumpGateTime * 24.0f + 80.0f));
    gameCam->SetYaw(gameCam->GetYaw() + (int)(jumpGateTime * 186.0f * (float)on));
    gameCam->SetZoomDistance(gameCam->GetZoomDistance() - (float)(int)(jumpGateTime * (float)on * (zoom * 1.653974f)));
    gameCam->SetNoTargetUpdates(5);
    if (jumpGateHurtDest) {
        for (int i = 0; i < nmPlayersAlive; i++) {
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            if ((eRandState >> 16) % 10 == 0) {
                Creature *c = player[playersAlive[i]].creature;
                if (jumpHidden == 0) {
                    Point3 off;
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = 50.0f;
                    Point3 from;
                    from.x = c->pos.x + off.x;
                    from.y = c->pos.y;
                    from.z = c->pos.z + off.z;
                    P_StartLightning(from, jumpGatePos, 0x1EC, 4, 7.7f, 4.4f, 0x5E808080);
                    fxRunCreatureShock(c->getModel(), &c->animation, c->pos, c->heading, &c->fx, 1.5f, c->speedScale, c->fE4,
                                       0x5E808080);
                }
                c->glow.pad = 0x40;
                c->glow.r2 = 10;
                c->glow.r = 10;
                c->glow.g2 = 10;
                c->glow.g = 10;
                c->glow.b2 = 0x80;
                c->glow.b = 0x80;
                c->glow.a = 0x40;
            }
        }
    } else {
        if (jumping == 30) {
            for (int i = nmPlayersAlive; i > 0; i--) {
                player[playersAlive[nmPlayersAlive - i]].creature->f0FC = frameNm;
                player[playersAlive[nmPlayersAlive - i]].creature->timers[10] = 0x78;
            }
        }
        int count = (int)(jumpGateTime * 35.0f);
        for (int i = 0; i < nmPlayersAlive; i++) {
            Creature *c = player[playersAlive[i]].creature;
            for (int k = 0; k < 50; k++) {
                Point3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 50.0f;
                Point3 from = c->pos;
                from.x += off.x;
                from.z += off.z;
                Point3 to = jumpGatePos;
                Point3 d;
                d.x = to.x - from.x;
                d.y = to.y - from.y;
                d.z = to.z - from.z;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                float t = (int)(eRandState >> 16) * 0.0000152587890625f;
                Point3 at;
                at.x = from.x + d.x * t;
                at.y = from.y + d.y * t;
                at.z = from.z + d.z * t;
                Point3 vel;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                vel.x = (int)(eRandState >> 16) * 0.0000152587890625f - 0.5f;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                vel.y = (int)(eRandState >> 16) * 0.0000152587890625f - 0.5f;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                vel.z = (int)(eRandState >> 16) * 0.0000152587890625f - 0.5f;
                vel.x *= 5.0f;
                vel.y *= 5.0f;
                vel.z *= 5.0f;
                P_AddParticle(&jumpParticleJump, &at, &vel, 0.0f);
            }
            _modelHeader *model = ((Player *)player[playersAlive[i]].creature)->modelHeader;
            int n = modelGetNmShadowPoints(model);
            for (int k = count; k > 0; k--) {
                Point3 spot;
                float spotF;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                Creature *p = player[playersAlive[i]].creature;
                modelGetShadowPos(model, &p->animation, p->pos, p->heading, (int)(eRandState >> 16) % n, &spot, &spotF, 0, 1.0f);
                Point3 vel;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                vel.x = (int)(eRandState >> 16) * 0.0000152587890625f - 0.5f;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                vel.y = (int)(eRandState >> 16) * 0.0000152587890625f - 0.5f;
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                vel.z = (int)(eRandState >> 16) * 0.0000152587890625f - 0.5f;
                vel.x *= 5.0f;
                vel.y *= 5.0f;
                vel.z *= 5.0f;
                P_AddParticle(&jumpParticleJump, &spot, &vel, 0.0f);
            }
        }
    }
}
#endif
