// VIWndReadMessage: opening its message, and its keys. The classes are partial.
#include "vimath.h"

enum VIUISoundId { VIUI_SOUND_BACK = 8 };

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown0[12];
};

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);

    VIStringTable strings;      // 0x00
    int language;               // 0x30
};

class VIUIWindow {
public:
    void Close(bool now);
    void Open(bool now);
    int Init(VIUI *ui, const VIVect2I &at, const VIVect2I &middle, int width, int rows, int style);
    void SetTitle(const unsigned short *title);

    int unknown0[93];
};

class VIWnd {
public:
    static VIUI *mUI;

    void SetFocus(VIWnd *wnd, bool on);
    void Leave()
    {
        visible = 0;
        SetFocus(parent, true);
    }

    int unknown0[5];
    VIWnd *parent;              // 0x14
    int unknown18;
    int visible;                // 0x1C
    int unknown20[2];
};

class VIWndReadMessage : public VIWnd {
public:
    void OnMessage(VIWnd *from, int message, int a, int b);
    void OnKeyDown(int key);
    void Prev();
    void Next();

    VIUIWindow window;          // 0x028
    unsigned short text[8192];  // 0x19C
    int unknown419C[2];
    int opened;                 // 0x41A4
};

void VIWndReadMessage::OnMessage(VIWnd *from, int message, int a, int b)
{
    if (message == 295) {
        VIWndReadMessage *wnd = (VIWndReadMessage *)b;
        if (wnd == this) {
            wnd->window.Close(true);
            VIUI *ui = mUI;
            wnd->window.Init(ui, VIVect2I(0, 0), VIVect2I(320, 246), 440, 10, 0);
            wnd->window.SetTitle(mUI->strings.GetString(789, mUI->language));
            wnd->window.Open(false);
            wnd->opened = 1;
        }
    }
}

void VIWndReadMessage::OnKeyDown(int key)
{
    switch (key) {
    case 138:
        Prev();
        break;
    case 139:
        Next();
        break;
    case 132:
        mUI->SoundPlay(VIUI_SOUND_BACK);
        Leave();
        break;
    }
}
