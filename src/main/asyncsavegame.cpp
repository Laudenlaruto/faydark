// asyncSaveGame (unit main/convertPointersToIndicies): the memory card state machine behind saving a game: configure, browse for the
// slot, pick the file name, snapshot the game to the RAM slot, write it, then wait for the player to confirm.
struct DirEnt {
    char b[0x40];
};
struct PadRec {
    int pad[22];
};

extern int ranConfig;
extern int ranBrowser;
extern int syncState;
extern int browserSlot;
extern int sortedDirCount;
extern int errorCondition;
extern int flareAlpha_00486CB0;
extern int flareDelta_00486CB4;
extern char configFormatted;
extern char MC_SavingOrLoading;
extern char MC_LastModeSuccessful;
extern char MC_KickProtect;
extern char whichPad;
extern signed char netNetworkMode;
extern signed char cutMode;
extern int actionCoolOff;
extern int gameControlPaused;
extern int padBackButton;
extern int padAcceptButton;
extern int padBackButtonFontChar;
extern int padAcceptButtonFontChar;
extern int cycleStart_1165 asm("cycleStart.1165");
extern char localSlotFileName_1166[] asm("localSlotFileName.1166");
extern PadRec netLocalPad[];
extern DirEnt sortedDir[];
extern DirEnt quickLoadStamp;
extern DirEnt MCA_DirContents;
extern char ramSlot[];
extern char levelName[];
extern char D_00474D40[];
extern char D_00474D50[];
extern char D_00474D60[];
extern char D_00474D70[];
extern char D_00474D88[];
extern char D_00474D98[];
extern char D_00474DA8[];
extern unsigned short hudFooterUni[];

extern "C" char *strcpy(char *, const char *);
unsigned short *textGetString(char *name);
int runConfigure(int mode, unsigned short *title, int arg);
int runBrowser(unsigned short *title);
void newMode(int a, int b);
void popPause(int a);
void startProgress(void);
void drawProgress(void);
void prepareBrowserUndo(void);
void undoBrowser(void);
int MCA_Busy(void);
int MCA_Cmd(int a, int b, int c, int d);
void resetWithClose(void);
void gameGetFullLevelName(char *buf);
void getBestSlotName(char *buf);
void modifyRamSlotForNetSave(void);
void unModifyRamSlotForNetSave(void);
void updateRamSlot(int a, int b);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
void memcardTitle(unsigned short *buf);
void hudShowMsg(unsigned short *title, unsigned short *a, unsigned short *b, int x, int y, int z);
void msgHudSetPlayerBusy(char pad, char busy);
int DLG_Active(void);

#ifdef NONMATCHING
// NONMATCHING draft, 289/393 aligned (0x624 vs 0x5d4; frame 832 vs 800): ours hoists the constant 1 into s0 and the cancel path
// is laid out differently. Written from the asm (state 0 pick the file name, 1 snapshot the game, 2 write the file, 3 wait for the fade
// then show the result, 4 wait for the confirm button, 9 error message). Retail reads the cop0 Count register into cycleStart in
// state 0 (mfc0, no C++ spelling), so that store is left out here.
void asyncSaveGame(void)
{
    unsigned short title[0x100];
    char name[0x100];

    for (;;) {
        if (ranConfig == 0) {
            int r = runConfigure(0, textGetString(D_00474D40), 0);
            if (r == -1) {
                ranConfig = 1;
                goto cancel;
            }
            if (r != 1)
                return;
            ranConfig = r;
        }
        if (ranBrowser == 0) {
            int r;
            if (configFormatted != 0) {
                r = 1;
            } else {
                r = runBrowser(textGetString(D_00474D50));
                if (r == -1)
                    goto cancel;
                if (r < 0) {
                    if (r == -2) {
                        ranConfig = 0;
                        continue;
                    }
                } else if (r == 0) {
                    return;
                }
            }
            if (r == 1) {
                MC_SavingOrLoading = 1;
                flareDelta_00486CB4 = 8;
                ranBrowser = 1;
                syncState = 0;
                startProgress();
            }
        }
        break;
    }
    {
        int a = flareAlpha_00486CB0 + flareDelta_00486CB4;
        if (a >= 0x80)
            a = 0x7F;
        else if (a < 0)
            a = 0;
        flareAlpha_00486CB0 = a;
    }
    if (syncState != 9 && syncState != 4)
        drawProgress();
    if (MCA_Busy() != 0)
        return;
    if (errorCondition != 0 && syncState != 9) {
        resetWithClose();
        syncState = 9;
    }
    switch (syncState) {
    case 0:
        MC_KickProtect = 1;
        gameGetFullLevelName(name);
        if (configFormatted != 0 || browserSlot == sortedDirCount)
            getBestSlotName(localSlotFileName_1166);
        else
            strcpy(localSlotFileName_1166, sortedDir[browserSlot].b);
        prepareBrowserUndo();
        syncState++;
        break;
    case 1:
        if (netNetworkMode != 0)
            modifyRamSlotForNetSave();
        else
            updateRamSlot(whichPad, 0);
        syncState++;
        break;
    case 2:
        MCA_Cmd(0, (int)localSlotFileName_1166, 0x202, 0);
        MCA_Cmd(5, (int)ramSlot, 0xB29C8, 0);
        MCA_Cmd(1, 0, 0, 0);
        MCA_Cmd(6, (int)localSlotFileName_1166, 0, 0);
        syncState++;
        break;
    case 3:
        if (flareDelta_00486CB4 > 0) {
            quickLoadStamp = MCA_DirContents;
            if (netNetworkMode != 0)
                unModifyRamSlotForNetSave();
            MC_LastModeSuccessful = 1;
            flareDelta_00486CB4 = -0x10;
            MC_KickProtect = 0;
            if (netNetworkMode != 0 && levelName[0] != 0)
                flareAlpha_00486CB0 = 0;
        } else if (flareAlpha_00486CB0 == 0) {
            flareDelta_00486CB4 = 8;
            syncState++;
        }
        break;
    case 4:
        usprintf(hudFooterUni, textGetString(D_00474D60), (float)padAcceptButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
        hudShowMsg(textGetString(D_00474D70), textGetString(D_00474D88), hudFooterUni, flareAlpha_00486CB0, 0, 0);
        if ((netNetworkMode == 0 || levelName[0] == 0) && cutMode == 0 && DLG_Active() == 0) {
            if (flareDelta_00486CB4 > 0) {
                if (netLocalPad[whichPad].pad[3] & padAcceptButton)
                    flareDelta_00486CB4 = -0x10;
                break;
            }
            if (flareAlpha_00486CB0 != 0)
                break;
        }
        if (netNetworkMode == 0)
            popPause(0);
        newMode(-1, 0);
        MC_SavingOrLoading = 0;
        actionCoolOff = 0xF;
        gameControlPaused = 0xF;
        msgHudSetPlayerBusy(whichPad, 0);
        break;
    case 9:
        usprintf(hudFooterUni, textGetString(D_00474D98), (float)padBackButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
        memcardTitle(title);
        hudShowMsg(title, textGetString(D_00474DA8), hudFooterUni, 0x80, 0, 0);
        if ((netLocalPad[whichPad].pad[3] & padBackButton) || (netNetworkMode != 0 && levelName[0] != 0)) {
            msgHudSetPlayerBusy(whichPad, 0);
            actionCoolOff = 0xF;
            MC_KickProtect = 0;
            undoBrowser();
            goto cancel;
        }
        break;
    }
    return;
cancel:
    msgHudSetPlayerBusy(whichPad, 0);
    newMode(-1, 0);
    if (netNetworkMode == 0)
        popPause(0);
}
#endif
