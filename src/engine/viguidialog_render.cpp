// VIGUIDialog::Render: the window with its text. The classes are partial.
#define VIUIWINDOW_FRAMES
#define VIUIWINDOW_STATE
#include "viuiwindow.h"

extern "C" void *memset(void *to, int value, unsigned int size);

class VIApp {
public:
    VIUI &UI() { return *(VIUI *)ui; }

    char pad0[0xB3F0];
    int ui[1];                  // 0xB3F0
};

class VIGUIDialog {
public:
    void Render();

    int unknown0[25];
    VIWnd *renderer;            // 0x064
    int unknown68[6];
    VIUIWindow window;          // 0x080
    unsigned short text[1024];  // 0x1F0
    char action[1024];          // 0x9F0
    int question;               // 0xDF0: with a yes and a no
    int lines;                  // 0xDF4
    int scroll;                 // 0xDF8
    int unknownDFC;
    int waiting;                // 0xE00: dots behind the text that move
    int ticks;                  // 0xE04
};

void VIGUIDialog::Render()
{
    if (!renderer)
        return;
    VIApp *app = renderer->GetAppPtr();
    if (!app)
        return;
    VIUI &ui = app->UI();
    ui.Begin2D();
    if (window.IsOpening() || window.IsOpen()) {
        window.Draw();
        VIVect2I end = window.End();
        float amount = -1.0f;
        if (lines >= 8)
            amount = (float)scroll / (float)(lines - 7);
        if (++ticks > 120)
            ticks = 0;
        window.DrawFrameVScroll(20, 0, 360, 9, amount);
        if (text[0]) {
            unsigned short shown[1027];
            memset(shown, 0, sizeof(shown));
            if (waiting) {
                if (ticks < 30)
                    VIString::snprintf16(shown, sizeof(shown), text);
                else if (ticks < 60)
                    VIString::snprintf16(shown, sizeof(shown), "%S.", text);
                else if (ticks < 90)
                    VIString::snprintf16(shown, sizeof(shown), "%S..", text);
                else
                    VIString::snprintf16(shown, sizeof(shown), "%S...", text);
            } else {
                VIString::snprintf16(shown, sizeof(shown), text, "", "", "", "");
            }
            window.TextBox(shown, 20, 1, 370, 7, VIColor32F(0.0f, 0.0f, 0.0f, 1.0f), scroll << 24);
        }
        if (!question)
            window.Text(window.T("|x Continue"), 153, 10, VIColor32F(0.0f, 0.0f, 0.0f, 1.0f), 0);
        else
            window.Text(window.T("|c Cancel"), 153, 10, VIColor32F(0.0f, 0.0f, 0.0f, 1.0f), 0);
    }
    ui.End2D();
}
