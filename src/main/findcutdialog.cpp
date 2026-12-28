// Unit main/findCutDialog: the cutscene player (the dialog table of a scene, camera, frame stepping).
#include "resource.h"
#include "findcutdialog.h"
#include "net.h"            // gameCam
#include "world.h"          // worldPlotRouteProcess
#include "script.h"         // scriptActivatePostAction
#include "pad.h"

extern char cutSceneName[];
extern unsigned int nmDialogNodes;      // how many dialog nodes the scene's .dbin holds
extern const char D_00484370[];         // "%s.lmp"
extern const char D_00484378[];         // "%s.dbin"

// Looks for the dialog file of the running cutscene (`<scene>.dbin` in the level's lump) and counts its nodes (0x448 bytes
// each). Returns the file's address, or 0 when the scene has none.
void *findCutDialog(void)
{
    char lumpName[0x50];
    char sceneName[0x50];
    char dialogName[0x50];
    sprintf(lumpName, D_00484370, engineCurrentLevelName);
    strcpy(sceneName, cutSceneName);
    if (strrchr(sceneName, '.'))
        *strrchr(sceneName, '.') = 0;
    sprintf(dialogName, D_00484378, sceneName);
    void *dialog = lumpFindResource(lumpName, dialogName);
    if (dialog)
        nmDialogNodes = (unsigned int)lumpFind(lumpLoad(lumpName), dialogName)->size / 0x448;
    else
        nmDialogNodes = 0;
    return dialog;
}

// Ends the cutscene mode: the scissor, camera and light settings go back to the game's and the loaded cutscene animations
// are freed.
void cutClear(void)
{
    engineScissory2 = 0x1BF;
    cutMode = 0;
    cutSkipMode = 0;
    engineScissory1 = 0;
    engineRemoveTask(cutRunFrameTask);
    engineRemoveTask(cutDrawFrame);
    worldSetFarClip(1800.0f);
    worldSetFrustum(50.0f, 1.33f, 80.0f, 1.0f);
    lightGlobalCharLightScale(1.0f);
    for (int i = 0; i < 2; i++) {
        if (anim_00790F60[i].data) {
            if (animationLoading) {
                animationLoading = 0;
                cdWait();
            }
            memFree(anim_00790F60[i].data);
            anim_00790F60[i].data = 0;
            anim_00790F60[i].size = 0;
        }
    }
    thereIsACutPlayer = 0;
}

int soundGetStreamPlayStatus(int stream);
int soundGetStreamAmountPlayed(int stream);
int netSendMessage(int handle, unsigned char *buf, int len);
int netGetNmConnectedPartners(void);

#ifdef NONMATCHING
// 181/191, same size: left are a branch-likely after the partner count test (the count clamps through atLeast, which
// gives retail's register compare) and the register order of the sound/animation position arithmetic.
// Runs one frame of the scene: the actors' msg_run, the route plotter, then every action due by `time`. Waits for the other
// players on a sync action (the time steps back one frame), and keeps the dialog actor's animation in step with the sound.
// Returns the time to go on with.
static inline int atLeast(int v, int lo) { return v < lo ? lo : v; }
float advanceFrame(float time)
{
    static int lastAmountPlayed;
    static float correction = 0.0f;
    for (int i = 0; i < nmActors; i++) {
        eRandState = displayFrame + i;
        if (actor[i].object)
            actor[i].object->msg_run();
    }
    worldPlotRouteProcess(1);
    displayFrame++;
    while (displayActionPos < nmActions && action[displayActionPos].time <= time) {
        Action *a = &action[displayActionPos++];
        if (!cutSkipMode && a->type == 0x3FF9D && cutPlayMode) {
            if (!netWeSentReady && !soundGetStreamPlayStatus(2)) {
                netWeSentReady = 1;
                netSendMessage(cutMsgHandler, 0, 0);
            }
            int partners = netGetNmConnectedPartners();
            if (netNmReady < atLeast(partners, 1)) {
                displayFrame--;
                cutTime -= 0.016666666f;
                time = displayFrame * 0.016666666f;
                displayActionPos--;
                break;
            }
            netWeSentReady = 0;
            netNmReady = 0;
        }
        executeAction(a);
    }
    if (dialogActor) {
        AnimationState *anim = &dialogActor->animation;
        int c = animFindComponentWithFlags(anim, 0x20);
        if (c >= 0) {
            int played = soundGetStreamAmountPlayed(2);
            if (played != lastAmountPlayed) {
                float sound = (played - 0x400) * 0.000072916701f;
                float pos = anim->slots[c].f18 * 0.016666666f - 0.07f;
                lastAmountPlayed = played;
                correction = sound - pos;
                if (fabsf(correction) < 0.02f)
                    correction = 0.0f;
                else if (pos < sound)
                    correction = 0.1f;
                else
                    correction = (-0.1f);
            }
            if (correction != 0.0f) {
                for (int i = 0; i < anim->count; i++)
                    anim->slots[i].f18 += correction;
            }
        }
    }
    return time;
}
#endif

extern const char D_004843B8[];         // "%s.anm"
void cdLoadAsync(char *name, void *dest, char *result, int size, int offset);
int cdIsBusy(void);
void cutInitScene(_cutscene *scene);
void engineSetDisplayDisable(int v);
void soundResetStream(int stream);
char *soundGetDialogFilename(void);
void matIdent(Matrix34 *m);
void matRot(Matrix34 *m, int axis, short angle);
extern struct pad pad[4];       // the variable hides the type name

extern const char D_004843C0[];         // "Player"
void soundClearStreamQue(int stream);
void objectCancelAllAlwaysDraw(void);
void unremoveMonster(GameObject *o);
void animRemoveNonpermanentAnimations(AnimationState *a);

// Draft. Ends a scene: puts the players where the scene's player actors stand (the others are moved to a free spot round
// them), deletes the objects the scene made and releases the others, and gives the camera, light and monsters back.
void cutStop(void)
{
    soundResetStream(2);
    if (!(soundGetStreamPlayStatus(0) & 0x100)) {
        if (soundGetStreamPlayStatus(0) & 0x80)
            soundResetStream(0);
        else
            soundClearStreamQue(0);
    }
    engineScissory2 = 0x1BF;
    cutMode = 0;
    thereIsACutPlayer = 0;
    cutSkipMode = 0;
    engineScissory1 = 0;
    engineRemoveTask(cutRunFrameTask);
    engineRemoveTask(cutDrawFrame);
    objectCancelAllAlwaysDraw();
    for (int i = 0; i < nmActors; i++) {
        if (!strcmp(actor[i].name, D_004843C0)) {
            if (actor[i].object && player[0].creature && player[0].hp > 0) {
                player[0].creature->pos = actor[i].object->pos;
                player[0].creature->heading = actor[i].object->heading;
                objectUpdateInGrid(player[0].creature);
            }
            for (int p = 1; p < nmPlayers; p++) {
                if (actor[i].object && player[p].creature && player[p].hp > 0) {
                    player[p].creature->pos = actor[i].object->pos;
                    player[p].creature->pos = objectFindEmptySpot(actor[i].object->pos, 0x24, 0xE, 0);
                    player[p].creature->heading = actor[i].object->heading + 0x1F40 * p;
                    player[p].creature->pos.z = worldFindHeight(world, player[p].creature->pos, 12.0f);
                    objectUpdateInGrid(player[p].creature);
                }
            }
        }
        if (actor[i].created) {
            delete actor[i].object;
        } else if (actor[i].object) {
            int old = actor[i].object->flags;
            actor[i].object->flags &= 0xFFF77FFF;
            if (old & 0x20)
                ((Creature *)actor[i].object)->processing &= 0xFE;
        }
    }
    if (!frontEndRunning) {
        for (int p = 0; p < nmPlayers; p++) {
            if (!player[p].creature)
                continue;
            if (player[p].hp <= 0)
                continue;
            animRemoveNonpermanentAnimations(&player[p].creature->animation);
        }
    }
    worldSetFarClip(1800.0f);
    worldSetFrustum(50.0f, 1.33f, 80.0f, 1.0f);
    lightGlobalCharLightScale(1.0f);
    if (flags & 8)
        objectIterateRunLists(unremoveMonster);
    else
        creature::wakeMonsters();
    if (flags & 0x10)
        engineScreenSlide = 0;
    for (int i = 0; i < 2; i++) {
        if (anim_00790F60[i].data) {
            if (animationLoading) {
                animationLoading = 0;
                cdWait();
            }
            memFree(anim_00790F60[i].data);
            anim_00790F60[i].data = 0;
            anim_00790F60[i].size = 0;
        }
    }
    if (dialogActor) {
        dialogActor->flags64 &= 0xFFFFFFFFEFFFFFFFLL;
        dialogActor = 0;
    }
}

struct Font;
extern Font *smallFont;
extern int subtitlesOn;
extern int displayTextDisable;
extern char levelName[];
extern const char D_00463F50[];         // "actintro"
void fontStart(Font *font, int a, unsigned int color, int b);
void fontEnd(void);
void fontScissor(int x1, int y1, int x2, int y2);
int fontPrintWrapCenteredu(int cx, int y, unsigned short *text, int maxWidth, int clipTop, int clipBottom, int lineHeight);
void hudLetterBox(void);
void resetScissor(void);

#ifdef NONMATCHING
// Draft, 173/342 aligned, 0x598 vs retail's 0x57c: retail walks the action list through a pointer bumped by 0x14 (the
// pointer-walk spellings tried came out worse) and keeps displayActionPos in a2 and the line count in t0 over the calls.
// Draws a scene's frame: the letterbox scissor, the subtitle of the current dialog line (in the intro scene, the text
// scrolls up as the voice goes; otherwise a line too long for the box slides up while the next line is due), the black bars.
void cutDrawFrame(void)
{
    unsigned short *line;
    if (!coreLoadingScreenRunning) {
    if (!frontEndRunning) {
        engineScissory1 = 0x3A - engineScreenSlide;
        engineScissory2 = 0x185 - engineScreenSlide;
    }
    resetScissor();
    if (cutInit) {
    if (displayFrame >= 2 && musicSize > 40000 && !strcmp(D_00463F50, &levelName[0x51])) {
        if (dialogPacket && displayDialogPos > 0 && displayDialogPos - 1 < (int)nmDialogNodes) {
            fontStart(smallFont, 5, 0x805A6E83, -1);
            line = textGetString(dialogPacket + displayDialogPos * 0x448 - 0x427);
            float speed = (fontPrintWrapCenteredu(0x140, 0x1D9 - (displayFrame >> 1), line, 0x26C, -100, -100, 0x21) * 0x357 + 0x537F0) /
                          (float)musicSize;
            line = textGetString(dialogPacket + displayDialogPos * 0x448 - 0x427);
            fontPrintWrapCenteredu(0x140, 0x1AC - (int)(displayFrame * speed), line, 0x26C, -100, 0x244, 0x21);
            fontEnd();
            displayTextDisable = 1;
        }
    }
    if (subtitlesOn && dialogPacket && !displayTextDisable && displayDialogPos > 0 && displayDialogPos - 1 < (int)nmDialogNodes &&
        strcmp(D_00463F50, &levelName[0x51])) {
        fontStart(smallFont, 7, 0x805A5A5A, -1);
        line = textGetString(dialogPacket + displayDialogPos * 0x448 - 0x427);
        int extra = fontPrintWrapCenteredu(0x140, 0x186, line, 0x26C, -100, -0x5A, 0x12) - 11;
        if (extra < 0x2B) {
            line = textGetString(dialogPacket + displayDialogPos * 0x448 - 0x427);
            fontPrintWrapCenteredu(0x140, 0x184, line, 0x26C, -100, 0x244, 0x12);
        } else {
            float time = displayFrame * 0.016666666f;
            int i = displayActionPos;
            if (i < nmActions && action[i].time < time) {
                i++;
                while (i < nmActions && action[i].time < time)
                    i++;
            }
            Action *prev = 0;
            for (; i >= 0; i--) {
                if (action[i].id == -99 && action[i].sub == 0 && action[i].time <= time) {
                    prev = &action[i];
                    break;
                }
            }
            float later = time + 0.001f;
            int j = displayActionPos;
            while (j > 0 && later <= action[j].time)
                j--;
            Action *next = 0;
            for (; j < nmActions; j++) {
                if (action[j].id == -99 && action[j].sub == 0 && later <= action[j].time) {
                    next = &action[j];
                    break;
                }
            }
            float start = prev->time;
            float end = next ? next->time : action[nmActions - 1].time;
            float half = (end - start - 0.5f) * 0.5f;
            int slide = 0;
            if (!(time - start < half)) {
                float f = (time - start - half) / (end - start - half - half);
                f = f > 0.0f ? f : 0.0f;
                f = f < 1.0f ? f : 1.0f;
                slide = (int)(f * (extra - 0x2B));
            }
            fontScissor(0, 0x179, 0x280, 0x1B1);
            line = textGetString(dialogPacket + displayDialogPos * 0x448 - 0x427);
            fontPrintWrapCenteredu(0x140, 0x184 - slide, line, 0x26C, 0x172, 0x1BA, 0x12);
        }
        fontEnd();
    }
    if (!frontEndRunning)
        hudLetterBox();
    }
    }
}
#endif

// Runs one frame of the scene: streams in the animation of the next dialog node (two buffers, filled alternately), advances the
// actions (unless the scene is being skipped), places the camera, and ends the scene once every action ran; the start button of
// any pad skips it (every action runs at once, with the display off).
void cutRunFrame(bool paused)
{
    char animName[0x50];
    Matrix34 view;
    static char animationLoaded;
    gameControlPaused = 0x3C;
    if (animationLoadPos <= displayDialogPos && dialogPacket && dlgDir) {
        if (animationLoaded) {
            animationLoaded = 0;
            animationLoadPos++;
            animationLoading = 0;
        } else if (anim_00790F60[0].data) {
            if (!cdIsBusy() && animationLoadPos < (int)nmDialogNodes && !anim_00790F60[animationLoadPos & 1].size) {
                sprintf(animName, D_004843B8, dialogPacket + animationLoadPos * 0x448 + 0x31);
                int i = 0;
                for (; dlgDir[i].name[0]; i++) {
                    if (!strcmp(animName, dlgDir[i].name)) {
                        cdLoadAsync(soundGetDialogFilename(), anim_00790F60[animationLoadPos & 1].data, &animationLoaded,
                                    dlgDir[i + 1].offset - dlgDir[i].offset, dlgDir[i].offset);
                        anim_00790F60[animationLoadPos & 1].size = 1;
                        animationLoading = 1;
                        break;
                    }
                }
                if (!dlgDir[i].name[0]) {
                    animationLoaded = 1;
                    anim_00790F60[animationLoadPos & 1].size = 0;
                }
            }
        }
    }
    lightGlobalCharLightScale(cutCurrentScene->charLightScale * 0.1f);
    if (!cutInit) {
        cutInitScene(cutCurrentScene);
        cutInit = 1;
    }
    float time = displayFrame * 0.016666666f;
    if ((!coreLoading || netNetworkMode) && !cutSkipMode && !paused)
        time = advanceFrame(time);
    setCamera(time);
    if (frontEndRunning)
        worldSetFrustum(myFOV, 1.33f, myFOV * 1.6f, 1.0f);
    else
        worldSetFrustum(myFOV, 1.33f, myFOV * 1.6f, 0.75f);
    matIdent(&view);
    matRot(&view, 0, 0x3FD3);
    matRot(&view, 1, myRoll);
    matRot(&view, 0, myPitch);
    matRot(&view, 2, myYaw);
    worldSetViewMatricies(&cutCameraPos, &view);
    worldSetViewCenter();
    if (coreLoadingScreenRunning)
        return;
    if (!frontEndRunning) {
        for (int i = 0; i < nmPlayers; i++) {
            if (pad[i].pressed & 0x800)
                cutSkipMode = 1;
        }
    }
    if (cutSkipMode) {
        engineSyncVBlank();
        engineSetDisplayDisable(1);
        cutSkipMode = 1;
        soundResetStream(2);
        if ((soundGetStreamPlayStatus(0) & 0x80) && !(soundGetStreamPlayStatus(0) & 0x100))
            soundResetStream(0);
        if (displayActionPos != nmActions) {
            do
                advanceFrame(displayFrame * 0.016666666f);
            while (displayActionPos != nmActions);
        }
    }
    if (displayActionPos == nmActions) {
        if (frontEndRunning) {
            displayFrame = 0;
            displayActionPos = 0;
            cutTime = 0;
            return;
        }
        cutStop();
        if (!(flags & 4) || cutSkipMode) {
            engineDisplayDisable = 3;
            coreStartLoading();
        }
        hudNoDraw = 0;
        gameCam->SetMode(1);
        gameCam->SetCutWasActive();
        scriptActivatePostAction();
    }
    eRandState = frameNm;
}

// Starts a cutscene: the loading screen (unless the scene brings none), the camera and the frame tasks that run and draw it.
void cutStartScene(_cutscene *scene, char *name)
{
    netWeSentReady = 0;
    netNmReady = 0;
    if (!(scene->flags & 2))
        coreStartLoading();
    gameNetKick(0);
    cutCurrentScene = scene;
    cutInit = 0;
    displayActionPos = 0;
    displayCutPos = 0;
    displayFrame = 1;
    cutTime = 0;
    cutMode = 1;
    cutPlayMode = 1;
    cutSkipMode = 0;
    dialogActor = 0;
    musicSize = 0;
    worldSetFarClip(1800.0f);
    gameControlPaused = 0x3C;
    hudNoDraw = 1;
    gameCam->SetMode(0);
    if (frontEndRunning != 0)
        worldSetFrustum(50.0f, 1.33f, 80.0f, 1.0f);
    else
        worldSetFrustum(50.0f, 1.33f, 80.0f, 0.75f);
    strcpy(cutSceneName, name);
    engineAddTask(cutRunFrameTask, 0x12C, (char *)D_00463FB0, 0);
    engineAddTask(cutDrawFrame, 0x12C, (char *)D_00463FC0, 1);
}

#ifdef NONMATCHING
extern char coreLoadingScreenRunning;
extern unsigned long long *glistp;
void drawAddToList(void *list, int slot, struct _texture *tex, struct _drawRecord *rec, int flags);

// Draft, 8/82 aligned, 0xd0 vs retail's 0x148 (GS packet builder with plain stores, see drawLines in main/ParticleDef;
// retail keeps the packet cursor, tags and DMA tag in a stack Packet). Puts the GS scissor
// registers back to the whole screen (x 0..0x4FF, y 0..0x1BF) with a one-register-pair packet added to draw list 4, unless
// the loading screen is running.
void resetScissor(void)
{
    if (coreLoadingScreenRunning)
        return;
    unsigned *tag = (unsigned *)glistp;
    tag[2] = 0x11000000;
    unsigned long long *gif = (unsigned long long *)(tag + 4);
    gif[0] = (unsigned long long)0x10000000 << 32 | 0x8000;
    gif[1] = 0xE;
    gif[2] = 0x01BF000004FF0000ull;
    gif[3] = 0x40;
    gif[4] = 0x01BF000004FF0000ull;
    gif[5] = 0x41;
    unsigned long long *end = gif + 6;
    gif[0] |= (((char *)end - (char *)gif) >> 3) - 2 >> 1;
    *(unsigned *)(tag + 3) = 0x50000000 | (((char *)end - (char *)(tag + 3)) - 4) >> 4;
    *(unsigned long long *)tag = (((char *)end - (char *)tag) >> 3) - 2 >> 1 | 0x10000000;
    unsigned long long *list = glistp;
    glistp = end;
    drawAddToList(list, 4, 0, 0, 0);
}
#endif
