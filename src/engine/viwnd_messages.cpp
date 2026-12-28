// Windows that open their frame when they get the focus: VIWndEula, VIWndMessage, VIWndMcErr. The classes are partial.
#include "vimath.h"

extern "C" int scePrintf(const char *format, ...);

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown[4];
};

class VIUI {
public:
    VIStringTable strings;      // 0x00
    int f10[8];
    int language;               // 0x30
};

class VIUIWindow {
public:
    int Init(VIUI *ui, const VIVect2I &at, const VIVect2I &middle, int width, int rows, int flags);
    void Open(bool now);
    void Close(bool now);
    void SetTitle(const unsigned short *text);
    const unsigned short *T(const unsigned short *text);

    char pad0[368];
};

class VIWnd {
public:
    int OnMessage(VIWnd *wnd, int message, int a, int b);

    static VIUI *mUI;

    char pad0[40];
};

class VIWndEula : public VIWnd {
public:
    void OnMessage(VIWnd *wnd, int message, int a, int b);

    VIUIWindow window;          // 0x0028
    char pad198[0x608 - 0x198];
    int first;                  // 0x0608
    char pad60C[0x2624 - 0x60C];
    int f2624;
};

class VIWndMessage : public VIWnd {
public:
    void OnMessage(VIWnd *wnd, int message, int a, int b);

    VIUIWindow window;          // 0x028
    unsigned short title[288];  // 0x198
    int answer;                 // 0x3D8
    VIVect2I middle;            // 0x3DC
    int width;                  // 0x3E4
    int rows;                   // 0x3E8
    int prompt;                 // 0x3EC
};

class VIWndMcErr : public VIWnd {
public:
    void OnMessage(VIWnd *wnd, int message, int a, int b);

    VIUIWindow window;          // 0x028
};

void VIWndEula::OnMessage(VIWnd *wnd, int message, int a, int b)
{
    VIWndEula *focus = (VIWndEula *)b;
    if (message == 295 && focus == this) {
        focus->window.Close(true);
        VIUI *ui = mUI;
        focus->window.Init(ui, VIVect2I(0, 0), VIVect2I(320, 224), 600, 18, 0);
        focus->window.SetTitle(mUI->strings.GetString(1596, mUI->language));
        focus->window.Open(false);
        focus->f2624 = 0;
        focus->first = 0;
    }
}

void VIWndMessage::OnMessage(VIWnd *wnd, int message, int a, int b)
{
    VIWndMessage *focus = (VIWndMessage *)b;
    if (message == 295) {
        if (focus == this) {
            focus->window.Close(true);
            focus->window.Init(mUI, VIVect2I(0, 0), focus->middle, focus->width, focus->rows, 0);
            focus->window.Open(false);
            focus->window.SetTitle(focus->window.T(focus->title));
            if (focus->prompt == 0)
                focus->answer = 0;
            else
                focus->answer = 1;
        }
    } else {
        VIWnd::OnMessage(wnd, message, a, b);
    }
}

void VIWndMcErr::OnMessage(VIWnd *wnd, int message, int a, int b)
{
    scePrintf("VIWndMcErr::OnMessage (From = %d, MessageId = %d, Param1 = %d, Param2 = %d)\n", wnd, message, a, b);
    if (message == 295) {
        scePrintf("VIWndMcErr::OnMessage VIWND_CHANGEFOCUS\n");
        if ((VIWnd *)b == this) {
            scePrintf("VIWndMcErr::OnMessage VIWND_CHANGEFOCUS Gained new focus\n");
            window.Close(true);
            VIUI *ui = mUI;
            window.Init(ui, VIVect2I(0, 0), VIVect2I(320, 246), 380, 7, 0);
            window.Open(false);
        }
        if ((VIWnd *)a == this)
            scePrintf("VIWndMcErr::OnMessage VIWND_CHANGEFOCUS Lost focus\n");
    } else {
        scePrintf("VIWndMcErr::OnMessage Default\n");
    }
}
