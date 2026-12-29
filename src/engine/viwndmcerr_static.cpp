// VIWndMcErr: the one window for errors of the memory card, and the functions that show it.
#include "vimath.h"

extern "C" {
void scePrintf(const char *format, ...);
void *memset(void *p, int c, unsigned int size);
int printf(const char *format, ...);
}

int VIMemCardStatus(int *room);
int VIMemCardIsPrepared();
int VIMemCardFormat();
int VIMemCardPrepare(int room);
int VIMemCardPadAsync(int size);
int VIMemCardAsyncIdle();
const char *VIMemCardProductId();

class VIGameOptions {
public:
    int Save();
};

VIGameOptions *VIGetGameOptions();
int VIMemCardWriteFile(const char *name, const void *data, int size);
int VIIsMcSameSession();
void VISetMcSessionId(unsigned long id);

class VITimer {
public:
    static long GetTime();
};

class VIString {
public:
    static char *str8to16(unsigned short *to, unsigned int size, const char *from);
    static unsigned short *strcat16(unsigned short *to, unsigned int size, const char *from);
    static unsigned short *strcat16(unsigned short *to, unsigned int size, const unsigned short *from);
    static unsigned short *strcpy16(unsigned short *to, unsigned int size, const unsigned short *from);
    static void snprintf16(unsigned short *to, int size, const char *format, ...);
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    char pad0[48];
};

class VIUI {
public:
    void Begin2D();
    void End2D();

    VIStringTable strings;      // 0x00
    int language;               // 0x30
};

enum VIUICOLOR {};

class VIWnd {
public:
    static VIUI *mUI;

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
    int Width() const { return width; }
    int Init(VIUI *ui, const VIVect2I &corner, const VIVect2I &middle, int width, int lines, int flags);
    int Open(bool now);
    int Draw();
    void DrawProgress(int x, int row, int width, float part);
    int CountLines(const unsigned short *text, int width);
    int TextBox(const unsigned short *text, int x, int row, int width, int lines, VIUICOLOR color, unsigned int flags);

    int unknown0[5];
    int width;                  // 0x14
    int unknown18[86];
};

struct VIConsolePad {
    int unknown0;
    float buttons[20];          // 0x04
};

class VIPad {
public:
    int Read(VIConsolePad &pad);
};

class VIWndMcErr : public VIWnd {
public:
    VIWndMcErr();
    virtual ~VIWndMcErr();
    virtual void OnMessage(VIWnd *from, int message, int a, int b);
    void GotoScreen(int next);
    void ExitMcErr(int newResult);
    void DrawPrompt(int line, const unsigned short *left, const unsigned short *right);
    // 0 to draw, 3 for a key.
    int ProcessScreen(int action, int key, int c);
    int ProcessScreen04(int action, int key, int c);
    int ProcessScreen10(int action, int key, int c);
    int ProcessScreen11(int action, int key, int c);
    int ProcessScreen12(int action, int key, int c);
    int ProcessScreen15(int action, int key, int c);
    int ProcessScreen16(int action, int key, int c);
    int ProcessScreen17(int action, int key, int c);
    int ProcessScreen20(int action, int key, int c);
    int ProcessScreen25(int action, int key, int c);
    int ProcessScreen30(int action, int key, int c);
    int ProcessScreen50(int action, int key, int c);
    int ProcessScreen52(int action, int key, int c);
    int ProcessScreen54(int action, int key, int c);
    int ProcessScreen60(int action, int key, int c);
    int ProcessScreen61(int action, int key, int c);
    int ProcessScreen62(int action, int key, int c);
    int ProcessScreen63(int action, int key, int c);
    int ProcessScreen64(int action, int key, int c);

    int f24;
    VIUIWindow window;          // 0x028
    int f198;                   // 0x198: which answer is chosen
    int screen;                 // 0x19C
    int f1A0;                   // 0x1A0: how often it was drawn
    VIVect2I position;          // 0x1A4
    VIWnd *parent;              // 0x1AC
    int mode;                   // 0x1B0
    int result;                 // 0x1B4
    VIConsolePad last;          // 0x1B8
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
    memset(&sWndMcErr.last, 0, sizeof(sWndMcErr.last));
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

int VIWndMcErr::ProcessScreen04(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen04(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    if (action == 0) {
        int lines = window.CountLines(ui->strings.GetString(951, ui->language), 460);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 500, lines, 0);
        window.Open(true);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(951, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        if (++f1A0 == 40) {
            switch (VIMemCardStatus(0)) {
            case 0:
            case 3:
                ExitMcErr(1);
                break;
            case 1:
                if (mode == 1)
                    GotoScreen(12);
                else
                    GotoScreen(10);
                break;
            case 2:
            case 4:
                if (mode == 1)
                    GotoScreen(17);
                else
                    GotoScreen(11);
                break;
            case 5:
                if (mode == 1)
                    GotoScreen(12);
                else
                    GotoScreen(10);
                break;
            }
        }
        ui->End2D();
    }
    return 0;
}

int VIWndMcErr::ProcessScreen10(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen10(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(962, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        window.Open(true);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(962, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (key == 134) {
            int status = VIMemCardStatus(0);
            if (status == 1 || status == 5)
                GotoScreen(15);
            else
                GotoScreen(4);
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen11(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen11(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(963, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        window.Open(true);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(963, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (key == 134) {
            switch (VIMemCardStatus(0)) {
            case 0:
            case 3:
                if (VIIsMcSameSession() == 1)
                    ExitMcErr(1);
                else
                    GotoScreen(16);
                break;
            case 2:
            case 4:
                GotoScreen(16);
                break;
            default:
                GotoScreen(4);
                break;
            }
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen12(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen12(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    unsigned short text[1024];
    const unsigned short *first = ui->strings.GetString(1611, ui->language);
    const unsigned short *second = ui->strings.GetString(1613, ui->language);
    VIString::snprintf16(text, sizeof(text), "%S %S", first, second);
    switch (action) {
    case 0: {
        int lines = window.CountLines(text, 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        window.Open(true);
        ui->Begin2D();
        f1A0++;
        if (f1A0 == 1)
            f198 = 1;
        window.Draw();
        window.TextBox(text, 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(21, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(22, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (!f198)
                ExitMcErr(0);
            else
                GotoScreen(4);
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen15(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen15(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(955, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        window.Open(true);
        ui->Begin2D();
        f1A0++;
        if (f1A0 == 1)
            f198 = 1;
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(955, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(969, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(896, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (!f198)
                ExitMcErr(3);
            else
                GotoScreen(4);
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen16(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen16(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(970, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        window.Open(true);
        ui->Begin2D();
        f1A0++;
        if (f1A0 == 1)
            f198 = 1;
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(970, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(969, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(896, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (!f198)
                ExitMcErr(3);
            else
                GotoScreen(4);
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen17(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen17(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    unsigned short text[1024];
    const unsigned short *first = ui->strings.GetString(1612, ui->language);
    const unsigned short *second = ui->strings.GetString(1613, ui->language);
    VIString::snprintf16(text, sizeof(text), "%S %S", first, second);
    switch (action) {
    case 0: {
        int lines = window.CountLines(text, 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        window.Open(true);
        ui->Begin2D();
        f1A0++;
        if (f1A0 == 1)
            f198 = 1;
        window.Draw();
        window.TextBox(text, 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(21, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(22, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (!f198)
                ExitMcErr(0);
            else
                GotoScreen(4);
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen20(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen20(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    unsigned short text[1024];
    const unsigned short *first = ui->strings.GetString(1626, ui->language);
    const unsigned short *second = ui->strings.GetString(957, ui->language);
    VIString::snprintf16(text, sizeof(text), "%S\n\n%S", first, second);
    switch (action) {
    case 0: {
        int lines = window.CountLines(text, 430);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 470, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(text, 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (key == 134) {
            GotoScreen(30);
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen25(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen25(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(961, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(961, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (key == 134) {
            GotoScreen(30);
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen30(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen30(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    if (action == 0) {
        int lines = window.CountLines(ui->strings.GetString(951, ui->language), 460);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 500, lines, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(951, VIWnd::mUI->language), 20, 0, window.Width() - 40, 256, (VIUICOLOR)0, 8);
        if (++f1A0 == 75) {
            int room;
            switch (VIMemCardStatus(&room)) {
            case 0:
            case 3:
                if (VIMemCardIsPrepared() == 1)
                    GotoScreen(63);
                else if (room < 3000)
                    GotoScreen(60);
                else
                    GotoScreen(61);
                break;
            case 2:
            case 4:
                printf("NOT FORMATTED\n");
                GotoScreen(50);
                break;
            case 1:
            case 5:
                GotoScreen(20);
                break;
            }
        }
        ui->End2D();
    }
    return 0;
}

int VIWndMcErr::ProcessScreen50(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen50(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(964, ui->language), 310);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 350, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(964, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        if (f1A0 == 0)
            f198 = 1;
        f1A0++;
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (key == 134) {
            ExitMcErr(0);
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen52(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen52(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    if (action == 0) {
        int lines = window.CountLines(ui->strings.GetString(959, ui->language), 540);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 580, lines, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(959, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        if (++f1A0 == 10) {
            if (VIMemCardFormat() < 0)
                GotoScreen(54);
            else
                ExitMcErr(1);
        }
        ui->End2D();
    }
    return 0;
}

int VIWndMcErr::ProcessScreen54(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen54(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(958, ui->language), 310);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 350, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(958, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (key == 134) {
            if (VIMemCardStatus(0) == 1)
                GotoScreen(20);
            else
                GotoScreen(30);
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen60(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen60(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(960, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(960, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(753, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (f198 == 1 || VIMemCardStatus(0) == 1)
                GotoScreen(20);
            else
                GotoScreen(30);
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen61(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen61(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    unsigned short text[1024];
    const unsigned short *first = ui->strings.GetString(974, ui->language);
    const unsigned short *second = ui->strings.GetString(956, ui->language);
    const unsigned short *third = ui->strings.GetString(967, ui->language);
    VIString::snprintf16(text, sizeof(text), "%S\n\n%S\n\n%S", first, second, third);
    switch (action) {
    case 0: {
        int lines = window.CountLines(text, 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(text, 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(21, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(22, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (f198 == 1)
                GotoScreen(20);
            else if (VIMemCardStatus(0) != 0)
                GotoScreen(30);
            else
                GotoScreen(62);
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

#ifdef NONMATCHING
// Retail goes past the second test after every GotoScreen(), and has the five calls apart. Of the remainder by 20 it has the trap only (0x109ec78).
int VIWndMcErr::ProcessScreen62(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen62(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    if (action == 0) {
        int lines = window.CountLines(ui->strings.GetString(968, ui->language), 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 1, 0);
        ui->Begin2D();
        window.Draw();
        if (++f1A0 == 5) {
            int room;
            if (VIMemCardStatus(0) != 0) {
                GotoScreen(64);
            } else {
                VIMemCardStatus(&room);
                if (room < 3000)
                    GotoScreen(60);
                else if (VIMemCardPrepare(-1) < 0)
                    GotoScreen(64);
                else if (VIMemCardPadAsync(2996) < 0)
                    GotoScreen(64);
            }
        }
        if (f1A0 > 5) {
            switch (VIMemCardAsyncIdle()) {
            case -1:
                GotoScreen(64);
                break;
            case 0: {
                int turn = f1A0 % 20;
                break;
            }
            case 1:
                printf("FINISHED: %d\n", f1A0);
                if (VIMemCardWriteFile(VIMemCardProductId(), "12345678", 8) < 0)
                    GotoScreen(64);
                else
                    GotoScreen(63);
                if (VIGetGameOptions()->Save() < 0)
                    GotoScreen(64);
                else
                    GotoScreen(63);
                break;
            }
        }
        window.TextBox(VIWnd::mUI->strings.GetString(968, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        float part = f1A0 * (1.0f / 640.0f);
        part = part >? 0.0f;
        part = part <? 1.0f;
        float shown = 0.0f;
        if (f1A0 > 5)
            shown = part * 0.9f + 0.1f;
        window.DrawProgress(40, lines, window.Width() - 80, shown);
        ui->End2D();
    }
    return 0;
}
#endif

int VIWndMcErr::ProcessScreen63(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen63(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    unsigned short text[1024];
    const unsigned short *first = ui->strings.GetString(973, ui->language);
    const unsigned short *second = ui->strings.GetString(965, ui->language);
    VIString::snprintf16(text, sizeof(text), "%S\n\n%S", first, second);
    switch (action) {
    case 0: {
        int lines = window.CountLines(text, 510);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 550, lines + 2, 0);
        ui->Begin2D();
        f1A0++;
        if (f1A0 == 1) {
            int room;
            unsigned long session;
            if (VIMemCardStatus(&room) == 0) {
                session = VITimer::GetTime() + room;
                VISetMcSessionId(session);
                printf("Writing session key (%ld) to memory card.\n", session);
                if (VIMemCardWriteFile("session.id", &session, sizeof(session)) < 0)
                    GotoScreen(64);
            } else {
                GotoScreen(64);
            }
        }
        window.Draw();
        window.TextBox(text, 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(786, VIWnd::mUI->language), 0);
        ui->End2D();
        break;
    }
    case 3:
        if (f1A0 >= 2 && key == 134)
            ExitMcErr(1);
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen64(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen64(Action = %d, Param1 = %d, Param2 = %d)\n", action, key, c);
    VIUI *ui = VIWnd::mUI;
    switch (action) {
    case 0: {
        int lines = window.CountLines(ui->strings.GetString(949, ui->language), 450);
        VIUI *owner = VIWnd::mUI;
        window.Init(owner, VIVect2I(0, 0), position, 490, lines + 2, 0);
        ui->Begin2D();
        window.Draw();
        window.TextBox(VIWnd::mUI->strings.GetString(949, VIWnd::mUI->language), 20, 0, window.Width() - 40, lines, (VIUICOLOR)0, 8);
        DrawPrompt(lines + 1, VIWnd::mUI->strings.GetString(896, VIWnd::mUI->language), VIWnd::mUI->strings.GetString(753, VIWnd::mUI->language));
        ui->End2D();
        break;
    }
    case 3:
        switch (key) {
        case 134:
            if (f198) {
                GotoScreen(20);
            } else {
                switch (VIMemCardStatus(0)) {
                case 0:
                    GotoScreen(62);
                    break;
                case 1:
                    GotoScreen(20);
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                    GotoScreen(30);
                    break;
                }
            }
            break;
        case 136:
            f198 = 0;
            break;
        case 137:
            f198 = 1;
            break;
        }
        break;
    }
    return 0;
}

int VIWndMcErr::ProcessScreen(int action, int key, int c)
{
    scePrintf("VIWndMcErr::ProcessScreen(mScreen = %d, Action = %d, Param1 = %d, Param2 = %d)\n", screen, action, key, c);
    switch (screen) {
    case 4:
        ProcessScreen04(action, key, c);
        break;
    case 10:
        ProcessScreen10(action, key, c);
        break;
    case 11:
        ProcessScreen11(action, key, c);
        break;
    case 12:
        ProcessScreen12(action, key, c);
        break;
    case 15:
        ProcessScreen15(action, key, c);
        break;
    case 16:
        ProcessScreen16(action, key, c);
        break;
    case 17:
        ProcessScreen17(action, key, c);
        break;
    case 20:
        ProcessScreen20(action, key, c);
        break;
    case 30:
        ProcessScreen30(action, key, c);
        break;
    case 50:
        ProcessScreen50(action, key, c);
        break;
    case 52:
        ProcessScreen52(action, key, c);
        break;
    case 54:
        ProcessScreen54(action, key, c);
        break;
    case 60:
        ProcessScreen60(action, key, c);
        break;
    case 61:
        ProcessScreen61(action, key, c);
        break;
    case 62:
        ProcessScreen62(action, key, c);
        break;
    case 63:
        ProcessScreen63(action, key, c);
        break;
    case 64:
        ProcessScreen64(action, key, c);
        break;
    }
    return 0;
}

void VIWndMcErr::DrawPrompt(int line, const unsigned short *left, const unsigned short *right)
{
    unsigned short text[256];
    scePrintf("VIWndMcErr::DrawPrompt()\n");
    int half = window.Width() >> 1;
    int third = window.Width() / 3;
    if (right) {
        if (f198 == 0) {
            VIString::str8to16(text, sizeof(text), "|q");
            VIString::strcat16(text, sizeof(text), left);
            VIString::strcat16(text, sizeof(text), "|w");
        } else {
            VIString::strcpy16(text, sizeof(text), left);
        }
        window.TextBox(text, third - 200, line, 400, 1, (VIUICOLOR)(f198 == 0), 8);
        if (f198 == 1) {
            VIString::str8to16(text, sizeof(text), "|q");
            VIString::strcat16(text, sizeof(text), right);
            VIString::strcat16(text, sizeof(text), "|w");
        } else {
            VIString::strcpy16(text, sizeof(text), right);
        }
        window.TextBox(text, third * 2 - 200, line, 400, 1, (VIUICOLOR)(f198 == 1), 8);
    } else {
        VIString::str8to16(text, sizeof(text), "|q");
        VIString::strcat16(text, sizeof(text), left);
        VIString::strcat16(text, sizeof(text), "|w");
        window.TextBox(text, half - 200, line, 400, 1, (VIUICOLOR)1, 8);
    }
}

int McErrSyncIdle(VIPad *pad)
{
    scePrintf("McErrSyncIdle ()\n");
    if (sWndMcErr.screen == 10)
        sWndMcErr.screen = 15;
    if (sWndMcErr.screen == 11)
        sWndMcErr.screen = 50;
    scePrintf("VIWndMcErr :: OnDrawSelf(mScreen = %d)\n", sWndMcErr.screen);
    sWndMcErr.ProcessScreen(0, 0, 0);
    if (pad) {
        VIConsolePad state;
        if (pad->Read(state)) {
            for (int i = 0; i < 20; i++) {
                if ((sWndMcErr.last.buttons[i] != 0.0f) != (state.buttons[i] != 0.0f)) {
                    if (state.buttons[i] != 0.0f) {
                        scePrintf("VIWndMcErr::OnKeyDown(KeyCode = %d)\n", i + 128);
                        sWndMcErr.ProcessScreen(3, i + 128, 0);
                    } else {
                        scePrintf("VIWndMcErr::OnKeyUp(KeyCode = %d)\n", i + 128);
                        sWndMcErr.ProcessScreen(4, i + 128, 0);
                    }
                }
            }
            sWndMcErr.last = state;
        }
    }
    return sWndMcErr.result;
}
