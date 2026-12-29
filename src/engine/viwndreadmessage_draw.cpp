// VIWndReadMessage::OnDrawSelf: the message with its scroll bar. The class is partial.
#define VIUIWINDOW_VSCROLL
#include "viuiwindow.h"

class VIWndReadMessage : public VIWnd {
public:
    virtual ~VIWndReadMessage();
    virtual void OnDraw();
    virtual void OnDrawSelf();

    int unknown24;
    VIUIWindow window;          // 0x0028
    int unknown198;
    unsigned short text[8192];  // 0x019C
    int rows;                   // 0x419C
    int topRow;                 // 0x41A0
    int opened;                 // 0x41A4
};

#ifdef NONMATCHING
// 74/90: retail keeps only the upper half of mUI's address for the second use (0x010D11F8, 0x010D12F4), ours the whole. `while (opened)` instead of
// `if (opened)` makes it exact, but nothing in retail's code shows a loop.
void VIWndReadMessage::OnDrawSelf()
{
    VIUI *ui = UI();
    unsigned short prompt[256];
    ui->Begin2D();
    window.Draw();
    if (opened) {
        rows = window.CountLines(text, 360);
        topRow = 0;
        opened = 0;
    }
    float amount = -1.0f;
    if (rows > 7)
        amount = (float)topRow / (float)(rows - 7);
    window.DrawFrameVScroll(40, 1, window.Width() - 80, 7, amount);
    window.TextBox(text, 40, 1, window.Width() - 80, 7, VIUICOLOR_NORMAL, topRow << 24);
    VIString::str8to16(prompt, sizeof(prompt), "|t ");
    VIString::strcat16(prompt, sizeof(prompt), UI()->GetString(750));
    window.Text(prompt, 40, 9, VIUICOLOR_NORMAL, 0);
    ui->End2D();
}
#endif
