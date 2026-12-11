// asyncSaveConfigSilent (unit main/loadPlayerInfo): the memory card state machine that writes the game configuration without
// the save browser (asyncMode 5, started by MC_SaveConfigSilent).
extern int ranConfig;
extern int syncState;
extern int errorCondition;
extern int MCA_Result;
extern int asyncMode;
extern int oldAsyncMode;
extern int gameBailFromGameLoop;
extern int gamePause;
extern int gameControlPaused;
extern int frontEndRunning;
extern int actionCoolOff;
extern int padBackButton;
extern int padBackButtonFontChar;
extern int netLocalPad[];
extern signed char saveConfigEndGame;
extern signed char netNetworkMode;
extern unsigned char pauseStackPos;
extern char pauseStack[];
extern char particlesPaused;
extern char MC_KickProtect;
extern char levelName[];
extern char D_00475420[];
extern char D_00474D98[];
extern char D_004753F0[];
extern char configFileName[];
extern char MC_GameConfig[];
extern unsigned short hudFooterUni[];

unsigned short *textGetString(char *name);
int runConfigure(int mode, unsigned short *title, int arg);
int MCA_Busy(void);
int MCA_Cmd(int a, int b, int c, int d);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
void memcardTitle(unsigned short *buf);
void hudShowMsg(unsigned short *title, unsigned short *a, unsigned short *b, int x, int y, int z);

#ifdef NONMATCHING
// NONMATCHING: 142/188 aligned (0x2e8 vs 0x2f0). The pause-stack pop is inlined three times (finish, config written, message
// dismissed); retail orders the syncState dispatch as 1, <2 then 0, else 9 and schedules the copies differently.
void asyncSaveConfigSilent(void)
{
    unsigned short buf[0x100];

    if (ranConfig == 0) {
        int r = runConfigure(0, textGetString(D_00475420), 0);
        if (r == -1) {
            ranConfig = 1;
            if (saveConfigEndGame)
                gameBailFromGameLoop = 0x65;
            goto finish;
        }
        if (r != 1)
            return;
        ranConfig = r;
    }
    if (MCA_Busy())
        return;
    if (syncState == 1) {
        if (errorCondition || MCA_Result < 0) {
            syncState = 9;
            return;
        }
        if (saveConfigEndGame)
            gameBailFromGameLoop = 0x65;
        oldAsyncMode = asyncMode;
        asyncMode = -1;
        syncState = 0;
        if (netNetworkMode == 0) {
            int p;
            pauseStackPos--;
            p = pauseStack[(signed char)pauseStackPos];
            gamePause = p;
            if (frontEndRunning == 0)
                particlesPaused = (unsigned char)pauseStack[(signed char)pauseStackPos];
            if (p == 0)
                gameControlPaused = 0x3C;
        }
        MC_KickProtect = 0;
    } else if (syncState == 0) {
        MC_KickProtect = 1;
        MCA_Cmd(0, (int)configFileName, 2, 0);
        MCA_Cmd(5, (int)MC_GameConfig, 0xFC, 0);
        MCA_Cmd(1, 0, 0, 0);
        syncState++;
    } else if (syncState == 9) {
        usprintf(hudFooterUni, textGetString(D_00474D98), (float)padBackButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
        memcardTitle(buf);
        hudShowMsg(buf, textGetString(D_004753F0), hudFooterUni, 0x80, 0, 0);
        if (!(netLocalPad[3] & padBackButton) && (netNetworkMode == 0 || levelName[0] == 0))
            return;
        actionCoolOff = 0xF;
        oldAsyncMode = asyncMode;
        asyncMode = -1;
        MC_KickProtect = 0;
        syncState = 0;
        if (netNetworkMode == 0) {
            int p;
            pauseStackPos--;
            p = pauseStack[(signed char)pauseStackPos];
            gamePause = p;
            if (frontEndRunning == 0)
                particlesPaused = (unsigned char)pauseStack[(signed char)pauseStackPos];
            if (p == 0)
                gameControlPaused = 0x3C;
        }
    }
    return;
finish:
    oldAsyncMode = asyncMode;
    asyncMode = -1;
    syncState = 0;
    if (netNetworkMode == 0) {
        int p;
        pauseStackPos--;
        p = pauseStack[(signed char)pauseStackPos];
        gamePause = p;
        if (frontEndRunning == 0)
            particlesPaused = (unsigned char)pauseStack[(signed char)pauseStackPos];
        if (p == 0)
            gameControlPaused = 0x3C;
    }
}
#endif
