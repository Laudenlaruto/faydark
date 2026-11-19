// Unit main/findCutDialog: the cutscene player (the dialog table of a scene, camera, frame stepping).
#include "resource.h"
#include "findcutdialog.h"
#include "net.h"            // gameCam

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
