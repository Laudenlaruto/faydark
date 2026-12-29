// VIWndDnas: its windows when it comes up, and the picture behind them. The classes are partial.
#include "viuiwindow.h"

extern "C" {
void *memset(void *to, int value, unsigned int size);
int VIHashResourceID(const char *name);
}

struct sceDNAS2Status {
    int code;                   // 0x00
    int sub_code;               // 0x04
    int progress;               // 0x08
    int unknownC;
};

class VIWndDnas : public VIWnd {
public:
    virtual ~VIWndDnas();
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);

    void DrawFakeSplashInterface();
    const unsigned short *DnasErrorString(sceDNAS2Status *status);

    int unknown24;
    VIUIWindow windows[2];      // 0x028
    class VIScene *scene;             // 0x308
    int logo;                   // 0x30C: -1 until it is looked up
    VIUIWindow window;          // 0x310
    sceDNAS2Status status;      // 0x480
    int failed;                 // 0x490
    int unknown494;
    VIWndMessage message;       // 0x498
};

void VIWndDnas::OnMessage(VIWnd *from, int message, int value, int extra)
{
    if (message == 295) {
        if ((VIWnd *)extra == this && (VIWnd *)value != &this->message) {
            windows[0].Init(UI(), VIVect2I(0, 350), VIVect2I(304, 360), 440, 1, 0);
            windows[0].Open(true);
            window.Close(true);
            window.Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 470, 5, 0);
            window.Open(false);
            window.SetTitle(UI()->GetString(761));
            windows[1].Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 480, 6, 0);
            windows[1].Open(false);
            windows[1].SetTitle(UI()->GetString(767));
            failed = 0;
            memset(&status, 0, sizeof(status));
        }
    } else {
        VIWnd::OnMessage(from, message, value, extra);
    }
}

void VIWndDnas::DrawFakeSplashInterface()
{
    VIUI *ui = UI();
    VIColor32F white(1.0f, 1.0f, 1.0f, 1.0f);
    VIColor32F yellow(1.0f, 1.0f, 0.0f, 1.0f);
    VIVect2I at;
    ui->Blit(VIHashResourceID("c:\\tmp\\srs\\conbk00.tga"), VIVect2I(0, 0), VIALPHABLEND_NONE, 1.0f, 0);
    ui->Blit(VIHashResourceID("c:\\tmp\\srs\\conbk10.tga"), VIVect2I(320, 0), VIALPHABLEND_NONE, 1.0f, 0);
}
