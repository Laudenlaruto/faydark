// asyncSaveConfig (unit main/convertPointersToIndicies): the memory card state machine that writes the game configuration
// after the configure screen (asyncMode 4); the silent variant skips the screen.
extern int ranConfig;
extern int syncState;
extern int errorCondition;
extern int MCA_Result;
extern int asyncMode;
extern int oldAsyncMode;
extern int gamePause;
extern int gameControlPaused;
extern int frontEndRunning;
extern int actionCoolOff;
extern int padBackButton;
extern int padBackButtonFontChar;
extern int delayCount;
extern int netLocalPad[];
extern signed char netNetworkMode;
extern unsigned char pauseStackPos;
extern char pauseStack[];
extern char particlesPaused;
extern char MC_KickProtect;
extern char levelName[];
extern char D_004753D8[];
extern char D_00474D98[];
extern char D_004753F0[];
extern char D_00475408[];
extern char configFileName[];
extern char MC_GameConfig[];
extern unsigned short hudFooterUni[];
extern unsigned short hudHeaderUni[];

unsigned short *textGetString(char *name);
int runConfigure(int mode, unsigned short *title, int arg);
int MCA_Busy(void);
int MCA_Cmd(int a, int b, int c, int d);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
void memcardTitle(unsigned short *buf);
void hudShowMsg(unsigned short *title, unsigned short *a, unsigned short *b, int x, int y, int z);

static inline void popPause(void)
{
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

#ifdef NONMATCHING
// NONMATCHING draft, 142/228 aligned (0x390 vs 0x384; retail reads pauseStack gp-relative, ours uses lui/addu, and it branches into the final message through a1=syncState): asyncSaveConfigSilent's twin with a countdown (delayCount, 2 per frame in the front
// end) before each step, and a "saving" header message while the card is busy.
void asyncSaveConfig(void)
{
    unsigned short buf[0x100];

    if (ranConfig == 0) {
        int r = runConfigure(0, textGetString(D_004753D8), 0);
        if (r == -1) {
            ranConfig = 1;
            oldAsyncMode = asyncMode;
            asyncMode = -1;
            syncState = 0;
            popPause();
            return;
        }
        if (r != 1)
            return;
        ranConfig = r;
    }
    if (frontEndRunning != 0)
        delayCount -= 2;
    else
        delayCount -= 1;
    if (MCA_Busy() == 0 && delayCount <= 0) {
        if (syncState == 1) {
            if (errorCondition || MCA_Result < 0) {
                syncState = 9;
            } else {
                oldAsyncMode = asyncMode;
                asyncMode = -1;
                syncState = 0;
                popPause();
                MC_KickProtect = 0;
            }
        } else if (syncState == 0) {
            MC_KickProtect = 1;
            MCA_Cmd(0, (int)configFileName, 2, 0);
            MCA_Cmd(5, (int)MC_GameConfig, 0xFC, 0);
            MCA_Cmd(1, 0, 0, 0);
            delayCount = 0xB4;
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
            popPause();
        }
    }
    if (syncState != 9) {
        memcardTitle(hudHeaderUni);
        hudShowMsg(hudHeaderUni, textGetString(D_00475408), 0, 0x80, 0, 0);
    }
}
#endif
