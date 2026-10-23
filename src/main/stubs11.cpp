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
