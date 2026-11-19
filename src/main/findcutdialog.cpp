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
    worldSetFrustum(50.0f, D_004801C8, 80.0f, 1.0f);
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

extern const float D_00480188;          // the animation's time unit
extern const float D_0048018C;          // seconds per sample of the dialog stream
extern const float D_00480190;          // how far the animation may drift from the sound
extern const float D_00480194;          // the sound's start offset
extern const float D_00480198;          // length of a frame
extern const float D_0048019C;          // speed-up
extern const float D_004801A0;          // slow-down
int soundGetStreamPlayStatus(int stream);
int soundGetStreamAmountPlayed(int stream);
int netSendMessage(int handle, unsigned char *buf, int len);
int netGetNmConnectedPartners(void);

#ifdef NONMATCHING
// 176/191 aligned, 0xc bytes short: retail compares the partner count against the register holding 1 (slt, not slti), keeps
// the correction branches without a filled delay slot, and loads the sound/animation constants in another order.
// Runs one frame of the scene: the actors' msg_run, the route plotter, then every action due by `time`. Waits for the other
// players on a sync action (the time steps back one frame), and keeps the dialog actor's animation in step with the sound.
// Returns the time to go on with.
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
            if (netNmReady < (partners >= 1 ? partners : 1)) {
                displayFrame--;
                displayActionPos--;
                time = displayFrame * D_00480198;
                cutTime -= D_00480198;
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
                float sound = (played - 0x400) * D_0048018C;
                float pos = anim->slots[c].f18 * D_00480188 - D_00480194;
                lastAmountPlayed = played;
                if (fabsf(sound - pos) < D_00480190)
                    correction = 0.0f;
                else if (pos < sound)
                    correction = D_0048019C;
                else
                    correction = D_004801A0;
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

extern const float D_004801AC;          // percent -> scale
extern const float D_004801B0;          // seconds per frame
extern const float D_004801B4;
extern const float D_004801B8;
extern const float D_004801BC;
extern const float D_004801C0;
extern const float D_004801C4;          // seconds per frame while skipping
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

#ifdef NONMATCHING
// 295/298 aligned, same size: only the delay slot of the branch past the skip loop differs (retail fills it with the load of
// frontEndRunning, ours with the hoisted constant of the loop).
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
    lightGlobalCharLightScale(cutCurrentScene->charLightScale * D_004801AC);
    if (!cutInit) {
        cutInitScene(cutCurrentScene);
        cutInit = 1;
    }
    float time = displayFrame * D_004801B0;
    if ((!coreLoading || netNetworkMode) && !cutSkipMode && !paused)
        time = advanceFrame(time);
    setCamera(time);
    if (frontEndRunning)
        worldSetFrustum(myFOV, D_004801B8, myFOV * D_004801B4, 1.0f);
    else
        worldSetFrustum(myFOV, D_004801C0, myFOV * D_004801BC, 0.75f);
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
                advanceFrame(displayFrame * D_004801C4);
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
#endif

#ifdef NONMATCHING
// 74/80 aligned, 8 bytes short: retail loads only the first frustum argument (50.0f) before the `frontEndRunning` test, the
// rest in each branch; ours also hoists the 80.0f and the 1.0f above it (a `?:` argument gave 72/80, 0x128).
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
        worldSetFrustum(50.0f, D_004801D4, 80.0f, 1.0f);
    else
        worldSetFrustum(50.0f, D_004801D4, 80.0f, 0.75f);
    strcpy(cutSceneName, name);
    engineAddTask(cutRunFrameTask, 0x12C, (char *)D_00463FB0, 0);
    engineAddTask(cutDrawFrame, 0x12C, (char *)D_00463FC0, 1);
}
#endif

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
