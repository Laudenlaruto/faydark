// Unit main/findCutDialog: the cutscene player (the dialog table of a scene, camera, frame stepping).
#include "resource.h"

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
