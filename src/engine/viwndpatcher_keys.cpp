// VIWndPatcher: its keys and messages, and the picture behind it. The classes are partial.
#define VIWNDMESSAGE_WHOLE
#define VIUIWINDOW_T16
#include "viuiwindow.h"

extern "C" int VIHashResourceID(const char *name);

int VISplashFxProcess(int frames);

class VIWndReadMessage : public VIWnd {
public:
    const unsigned short *Message() const;
    void Clear();
};

class VIWndPatcher : public VIWnd {
public:
    virtual ~VIWndPatcher();
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);

    void DrawFakeSplashInterface();

    int unknown24;
    VIUIWindow windows[3];      // 0x028
    int selection;              // 0x478
    int state;                  // 0x47C
    float progress;             // 0x480
    int restartRequired;        // 0x484
    int quitting;               // 0x488: -1, 1 while it is asked
    int failed;                 // 0x48C
    int asked;                  // 0x490
    int unknown494;
    VIWndMessage message;       // 0x498
    VIWndReadMessage readMessage;   // 0x908
};

void VIWndPatcher::OnKeyDown(int key)
{
    switch (key) {
    case 138:
        if (state == 4 && *readMessage.Message()) {
            if (selection > 0) {
                selection--;
                windows[2].ResetTickPulse();
                UI()->SoundPlay(VIUISOUND_KEY);
            } else {
                UI()->SoundPlay(VIUISOUND_NO);
            }
        }
        break;
    case 139:
        if (state == 4 && *readMessage.Message()) {
            if (selection < 1) {
                selection++;
                windows[2].ResetTickPulse();
                UI()->SoundPlay(VIUISOUND_KEY);
            } else {
                UI()->SoundPlay(VIUISOUND_NO);
            }
        }
        break;
    case 134:
        if (state == 4 && !failed) {
            if (selection == 0) {
                readMessage.Show();
                SetFocus(&readMessage, true);
                UI()->SoundPlay(VIUISOUND_ALERT);
            } else if (!restartRequired) {
                UI()->SoundPlay(VIUISOUND_KEY);
                SetFocus(0, true);
            } else {
                SetFocus(0, true);
            }
        } else if (state == 2 || state == 7) {
            restartRequired = 1;
            UI()->SoundPlay(VIUISOUND_NO);
            SetFocus(0, true);
        }
        break;
    case 132:
        if (state == 4 && !failed && !restartRequired) {
            quitting = 1;
            UI()->SoundPlay(VIUISOUND_ALERT);
            message.Setup(UI()->GetString(785), UI()->GetString(810), (VIMESSAGEPROMPT)2, windows[2].Middle(), 400);
            message.Show();
            SetFocus(&message, true);
        }
        break;
    }
}

void VIWndPatcher::OnMessage(VIWnd *from, int message, int value, int extra)
{
    switch (message) {
    case 295:
        if ((VIWnd *)extra == this && (VIWnd *)value != &readMessage && (VIWnd *)value != &this->message) {
            windows[0].Init(UI(), VIVect2I(0, 350), VIVect2I(304, 360), 440, 1, 0);
            windows[0].Open(true);
            windows[2].Close(true);
            windows[2].Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 430, 4, 0);
            windows[2].Open(false);
            windows[2].SetTitle(UI()->GetString(811));
            windows[1].Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 480, 6, 0);
            windows[1].Open(false);
            windows[1].SetTitle(UI()->GetString(767));
            readMessage.Clear();
            selection = 0;
            progress = 0;
            quitting = -1;
            restartRequired = 0;
            failed = 0;
            asked = 0;
        }
        if ((VIWnd *)extra == this && (VIWnd *)value == &readMessage) {
            if (restartRequired == 1 && !asked) {
                failed = 1;
                asked = 1;
            }
        }
        break;
    case 307:
        if (quitting == 0) {
            SetFocus(this, true);
        } else if (quitting == 1) {
            if (this->message.selection == 1) {
                SetFocus(this, true);
            } else {
                state = -1;
                SetFocus(0, true);
            }
        }
        break;
    default:
        VIWnd::OnMessage(from, message, value, extra);
        break;
    }
}

void VIWndPatcher::DrawFakeSplashInterface()
{
    VIUI *ui = UI();
    VIColor32F white(1.0f, 1.0f, 1.0f, 1.0f);
    VIColor32F yellow(1.0f, 1.0f, 0.0f, 1.0f);
    VIVect2I at;
    ui->Blit(VIHashResourceID("splash00.tga"), VIVect2I(0, 0), VIALPHABLEND_NONE, 1.0f, 0);
    ui->Blit(VIHashResourceID("splash10.tga"), VIVect2I(320, 0), VIALPHABLEND_NONE, 1.0f, 0);
    VISplashFxProcess(1);
    VIUIWindow &window = windows[0];
    int half = window.Width() / 2;
    int columns[5] = { 0, half, half * 2, half * 3, half * 4 };
    unsigned short text[256];
    VIString::str8to16(text, 512, "|>");
    VIString::strcat16(text, 512, UI()->GetString(790));
    VIString::strcat16(text, 512, "|<");
    window.TextBox(window.T(text), columns[0] - 10, 0, columns[1] - columns[0] + 20, 1, yellow, 9);
    window.TextBox(UI()->GetString(1635), columns[1] - 20, 0, columns[2] - columns[1] + 20, 1, white, 9);
    window.TextBox(UI()->GetString(422), columns[2] - 10, 0, columns[3] - columns[2] + 20, 1, white, 9);
}
