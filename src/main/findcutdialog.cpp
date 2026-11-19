// Unit main/findCutDialog: the cutscene player (the dialog table of a scene, camera, frame stepping).
#include "resource.h"
#include "findcutdialog.h"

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
