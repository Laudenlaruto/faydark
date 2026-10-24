// Small hud/memory-card/camera helpers (6-14 instructions).
extern "C" void *memset(void *p, int c, unsigned int n);

class Camera {
public:
    void Update();
};

struct Megatile {
    char *f00;
    char pad004[4];
    char *f08;
    char pad00C[0xC8 - 0xC];
    char *fC8;
};

extern int textBodyLen;
extern char textBody[0x800];
extern int netWaitMsgHandler;
extern int hudMsgHandle;
extern int disableMC;
extern int asyncMode;
extern int errorCondition;
extern int MCA_Slot;
extern int MCA_Port;
extern Camera *gameCam;
extern char netNetworkMode;
extern char MC_ProtectRamSlot;
extern char ramSlot[0xB29C8];
extern char quickLoadStamp[0x40];
extern int ranConfig;
extern int delayCount;
extern char D_0046A868[];

int netSendMessage(int handle, unsigned char *buf, int len);
int netRegisterMessageHandler(void (*cb)(unsigned char *, int));
void hudMsgCallback(unsigned char *buf, int n);
void netWaitCallBack(unsigned char *buf, int n);
void helpMessageFrame();
int engineAddTask(void (*fn)(), int prio, char *name, int flags);
void MCA_ClearInfo();
void stopCardQuery();
void newMode(int mode, int keep);
void pushPause();

extern int clearBytes;
extern int queueEnd;
extern int queueStart;
extern int checkResults;
extern int lastDirCount;
extern int MCA_FileOpen;
extern char nullBuff[];
extern int actionCoolOff;
extern int curPlaySeconds;
extern int delayCount;
extern char MC_SavingOrLoading;
extern int curAct;
extern char D_00474CC8[];

void resetQuickLoad();
void MC_ResetRamSlot();
void MC_SetNewAct(int act);
int engineTaskActive(char *name);
void jumpGateHubReset(int act);

void MCA_Init()
{
    clearBytes = -1;
    queueEnd = 0;
    queueStart = 0;
    checkResults = 0;
    lastDirCount = 0;
    MCA_Port = 0;
    MCA_Slot = 0;
    MCA_FileOpen = 0;
    MCA_ClearInfo();
    memset(nullBuff, 0, 0x4000);
}

void MC_NewGame(int fresh)
{
    delayCount = -1;
    errorCondition = 0;
    actionCoolOff = 0;
    curPlaySeconds = 0;
    resetQuickLoad();
    if (fresh == 0)
        MC_SetNewAct(0);
    MC_ResetRamSlot();
}

// Matched by the permuter farm (1 changed lines from the draft).
void MC_SetNewAct(int act) {
    if (!MC_SavingOrLoading) {
        if (engineTaskActive(D_00474CC8)) {
            curAct = act;
        }
        else {
            MC_ResetRamSlot();
            jumpGateHubReset(act);
            curAct = act;
        }
    }
    else {
        curAct = act;
    }
    curAct = act;
}


extern "C" char *strcpy(char *dst, const char *src);
extern "C" unsigned int strlen(const char *s);

void hudNetLevelWarp(char *level)
{
    unsigned char buf[0x50];
    buf[0] = 6;
    strcpy((char *)buf + 1, level);
    netSendMessage(hudMsgHandle, buf, strlen(level) + 2);
}

void MC_ByteCopy(void *dst, void *src, int n)
{
    for (int i = 0; i < n; i++)
        ((char *)dst)[i] = ((unsigned char *)src)[i];
}

void resetTextBody()
{
    textBodyLen = 0;
    memset(textBody, 0, 0x800);
}

void hudNetWaitMsgStart()
{
    unsigned char buf[0x100];
    buf[0] = 0;
    netSendMessage(netWaitMsgHandler, buf, 1);
}

int MC_Busy()
{
    if (disableMC)
        return 0;
    if (asyncMode != -1)
        return 1;
    return errorCondition != 0;
}

void megatileItemInit(Megatile *m, void *off)
{
    m->f00 += (int)off;
    m->f08 += (int)off;
    m->fC8 += (int)off;
}

void MC_Reset()
{
    MCA_ClearInfo();
    MCA_Port = -1;
    MCA_Slot = -1;
}

void gameCameraTask()
{
    if (gameCam && !netNetworkMode)
        gameCam->Update();
}

void hudInitNet()
{
    hudMsgHandle = netRegisterMessageHandler(hudMsgCallback);
    netWaitMsgHandler = netRegisterMessageHandler(netWaitCallBack);
}

void helpMessageInit() { engineAddTask(helpMessageFrame, 0x32, D_0046A868, 1); }

void msgHudAssignQuickSpell(int a, int b, int c)
{
    unsigned char buf[0x190];
    buf[0] = 0;
    buf[1] = a;
    buf[2] = b;
    buf[3] = c;
    netSendMessage(hudMsgHandle, buf, 4);
}

void msgHudRecall(char c)
{
    unsigned char buf[0x190];
    buf[0] = 3;
    buf[1] = c;
    netSendMessage(hudMsgHandle, buf, 2);
}

void MC_ResetRamSlot()
{
    if (!MC_ProtectRamSlot)
        memset(ramSlot, 0, 0xB29C8);
}

void resetQuickLoad() { memset(quickLoadStamp, 0, 0x40); }

void MC_Configure()
{
    stopCardQuery();
    newMode(0, 0);
}

void MC_SaveConfig()
{
    if (!disableMC) {
        ranConfig = 0;
        delayCount = 0;
        pushPause();
        newMode(4, 0);
    }
}
