// VIWndMcErr: the one window for errors of the memory card, and the functions that show it.
#include "vimath.h"

extern "C" {
void scePrintf(const char *format, ...);
void *memset(void *p, int c, unsigned int size);
}

class VIWnd {
public:
    VIWnd();

    char pad0[0x1C];
    int f1C;                    // 0x1C
    virtual ~VIWnd();           // vtable at 0x20
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void OnMessage(VIWnd *from, int message, int a, int b);
};

class VIUIWindow {
public:
    VIUIWindow();
    ~VIUIWindow();

    int unknown[92];
};

class VIWndMcErr : public VIWnd {
public:
    virtual void OnMessage(VIWnd *from, int message, int a, int b);
    VIWndMcErr();
    virtual ~VIWndMcErr();
    void GotoScreen(int next);
    void ExitMcErr(int newResult);

    int f24;
    VIUIWindow window;          // 0x028
    int f198;                   // 0x198
    int screen;                 // 0x19C
    int f1A0;                   // 0x1A0
    VIVect2I position;          // 0x1A4
    VIWnd *parent;              // 0x1AC
    int mode;                   // 0x1B0
    int result;                 // 0x1B4
    int state[21];              // 0x1B8
};

VIWndMcErr sWndMcErr;
extern int mcErrOn;

VIWndMcErr::VIWndMcErr()
{
    scePrintf("VIWndMcErr::VIWndMcErr\n");
}

VIWndMcErr::~VIWndMcErr()
{
    scePrintf("VIWndMcErr::~VIWndMcErr\n");
}

void VIWndMcErr::GotoScreen(int next)
{
    scePrintf("VIWndMcErr::GotoScreen %d\n", next);
    screen = next;
    f1A0 = 0;
    f198 = 0;
}

void VIWndMcErr::ExitMcErr(int newResult)
{
    scePrintf("VIWndMcErr::ExitMcErr(Rval = %d)\n", newResult);
    if (parent) {
        parent->OnMessage(this, 4354, 0, 0);
        parent->OnMessage(this, 4358, newResult, 0);
    } else {
        result = newResult;
    }
}

VIWndMcErr *McErrWnd()
{
    return &sWndMcErr;
}

int McErrSyncSet(const VIVect2I &position, int screen)
{
    scePrintf("McErrSyncSet (InitialScreen = %d)\n", screen);
    sWndMcErr.position = position;
    sWndMcErr.parent = 0;
    sWndMcErr.result = 0;
    sWndMcErr.GotoScreen(screen);
    memset(sWndMcErr.state, 0, sizeof(sWndMcErr.state));
    return 0;
}

int McErr(VIWnd *parent, const VIVect2I &position, int screen)
{
    scePrintf("McErr (sWndMcErr = %d, Parent = %d, InitialScreen = %d)\n", &sWndMcErr, parent, screen);
    sWndMcErr.screen = screen;
    sWndMcErr.position = position;
    sWndMcErr.parent = parent;
    sWndMcErr.mode = 0;
    parent->OnMessage(&sWndMcErr, 4352, (int)&sWndMcErr, 0);
    mcErrOn = 1;
    parent->OnMessage(&sWndMcErr, 4356, (int)&sWndMcErr, 0);
    mcErrOn = 0;
    sWndMcErr.GotoScreen(screen);
    return 0;
}

void McErrSetMode(int mode)
{
    scePrintf("McErrSetMode (Mode = %d)\n", mode);
    sWndMcErr.mode = mode;
}
