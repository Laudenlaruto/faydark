// VIWndOptions: the drawing of the window and of its page about the interface. The classes are partial.
#include "viuiwindow.h"

class VIBattleMusic {
public:
    void Play(int music);
    void Stop(bool now);
    void StopNow();
    int Track() const { return music; }
    void Process();

    int unknown0;
    int music;                  // 0x04
    int unknown8[6];
};

class VIGameOptions {
public:
    int CameraType() const { return cameraType; }
    int CameraAxis() const { return cameraAxis; }
    int CompactKeyboard() const { return compactKeyboard; }

    char unknown0[4];
    unsigned char music;        // 0x04
    char unknown5;
    unsigned char cameraType;   // 0x06
    unsigned char cameraAxis;   // 0x07
    char unknown8[0x91 - 8];
    unsigned char compactKeyboard;  // 0x91
};

VIGameOptions *VIGetGameOptions();
unsigned int VIGetFeatureFlags();

extern const unsigned short *sBattleMusicText[10];
extern const unsigned short *sSoundOutputText[2];
extern const unsigned short *sCompactKeyboardText[2];
extern const unsigned short *sOnOffText[2];
extern const unsigned short *sCameraTypeText[2];
extern const unsigned short *sCameraAxisText[2];

class VIWndOptions : public VIWnd {
public:
    void OnDrawSelf();
    void DrawMainMenu();
    void DrawGameOptions();
    void DrawInterfaceOptions();
    void DrawSoundOptions();
    int SaveAndExit();

    int unknown24;
    VIUIWindow windows[3];      // 0x028
    int page;                   // 0x478: -1 for none
    int item;                   // 0x47C
    int help;                   // 0x480
    char unknown484[0x498 - 0x484];
    unsigned char autoAttack;   // 0x498
    unsigned char unknown499;   // 0x499: the fifth row
    char unknown49A[2];
    int cursor;                 // 0x49C
    int noCard;                 // 0x4A0
    int saving;                 // 0x4A4: frames until the options are saved
    int saveFailed;             // 0x4A8
    VIWnd *child;               // 0x4AC
    VIBattleMusic music;        // 0x4B0
};

void VIWndOptions::OnDrawSelf()
{
    VIUI *ui = UI();
    VIGameOptions *options = VIGetGameOptions();

    if (child && !noCard) {
        RemoveChild(child);
        child = 0;
    }
    if (!sBattleMusicText[0]) {
        sBattleMusicText[0] = UI()->GetString(0x205);
        sBattleMusicText[1] = UI()->GetString(0x31B);
        sBattleMusicText[2] = UI()->GetString(0x31C);
        if (VIGetFeatureFlags() & 0x100) {
            sBattleMusicText[3] = UI()->GetString(0x31D);
            sBattleMusicText[4] = UI()->GetString(0x31E);
            sBattleMusicText[5] = UI()->GetString(0x31F);
            sBattleMusicText[6] = UI()->GetString(0x628);
            sBattleMusicText[7] = UI()->GetString(0x629);
            sBattleMusicText[8] = UI()->GetString(0x62A);
            sBattleMusicText[9] = UI()->GetString(0x65E);
        }
        sSoundOutputText[0] = UI()->GetString(0x30D);
        sSoundOutputText[1] = UI()->GetString(0x324);
        sCompactKeyboardText[0] = UI()->GetString(0x322);
        sCompactKeyboardText[1] = UI()->GetString(0x2F3);
        sOnOffText[0] = UI()->GetString(0x228);
        sOnOffText[1] = UI()->GetString(0x227);
        sCameraTypeText[0] = UI()->GetString(0x325);
        sCameraTypeText[1] = UI()->GetString(0x44);
        sCameraAxisText[0] = UI()->GetString(0x310);
        sCameraAxisText[1] = UI()->GetString(0x30B);
    }
    if (mFocus != this)
        windows[0].ResetTickPulse();
    if (page == 2) {
        if (VIGetFeatureFlags() & 0x100) {
            unsigned int track = options->music;
            if (track < 9)
                music.Play(track);
            else
                music.Stop(false);
        } else {
            int track = options->music;
            if (track != music.Track())
                music.Play(track);
            else
                music.Play(-1);
        }
    } else {
        music.StopNow();
    }
    music.Process();
    ui->Begin2D();
    DrawMainMenu();
    switch (page) {
    case 0:
        DrawGameOptions();
        break;
    case 1:
        DrawInterfaceOptions();
        break;
    case 2:
        DrawSoundOptions();
        break;
    }
    if (saving) {
        saving--;
        windows[2].Init(UI(), VIVect2I(0, 0), VIVect2I(windows[0].middle), 400, 3, 0);
        windows[2].Open(true);
        windows[2].Draw();
        windows[2].TextBox(UI()->GetString(0x64F), 40, 0, windows[2].Width() - 80, 3, VIUICOLOR_NORMAL, 8);
        if (saving == 0)
            SaveAndExit();
    }
    if (saveFailed) {
        windows[2].Init(UI(), VIVect2I(0, 0), VIVect2I(windows[0].middle), 440, 6, 0);
        windows[2].Open(true);
        windows[2].Draw();
        windows[2].TextBox(UI()->GetString(0x650), 40, 0, windows[2].Width() - 80, 4, VIUICOLOR_NORMAL, 8);
        windows[2].TextBox(windows[2].T("|qOk|w"), 40, 5, windows[2].Width() - 80, 1, VIUICOLOR_NORMAL, 8);
    }
    ui->End2D();
}

void VIWndOptions::DrawInterfaceOptions()
{
    VIGameOptions *options = VIGetGameOptions();

    switch (item) {
    case 0:
        help = 10;
        break;
    case 1:
        help = 0;
        break;
    case 2:
        help = 1;
        break;
    case 3:
        help = 6;
        break;
    case 4:
        help = 11;
        break;
    }
    windows[1].Draw();
    windows[1].TextBox(windows[1].T("Auto Attack"), 40, 1, windows[1].Width() - 80, 1, item == 0 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(0x2EB), 40, 2, windows[1].Width() - 80, 1, item == 1 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(0x2F0), 40, 3, windows[1].Width() - 80, 1, item == 2 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(0x31A), 40, 4, windows[1].Width() - 80, 1, item == 3 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    if (VIGetFeatureFlags() & 0x200)
        windows[1].TextBox(UI()->GetString(0x644), 40, 5, windows[1].Width() - 80, 1, item == 4 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TickR(36, item + 1, true);

    windows[1].DrawFrame(windows[1].Width() - 176, 1, 132, 1, item == 0 ? 0x60 : 0x40);
    windows[1].TextBox(sOnOffText[autoAttack], windows[1].Width() - 176, 1, 132, 1, VIUICOLOR_NORMAL, 8);
    windows[1].DrawFrame(windows[1].Width() - 176, 2, 132, 1, item == 1 ? 0x60 : 0x40);
    windows[1].TextBox(sCameraTypeText[options->CameraType()], windows[1].Width() - 176, 2, 132, 1, VIUICOLOR_NORMAL, 8);
    windows[1].DrawFrame(windows[1].Width() - 176, 3, 132, 1, item == 2 ? 0x60 : 0x40);
    windows[1].TextBox(sCameraAxisText[options->CameraAxis()], windows[1].Width() - 176, 3, 132, 1, VIUICOLOR_NORMAL, 8);
    windows[1].DrawFrame(windows[1].Width() - 176, 4, 132, 1, item == 3 ? 0x60 : 0x40);
    windows[1].TextBox(sCompactKeyboardText[options->CompactKeyboard()], windows[1].Width() - 176, 4, 132, 1, VIUICOLOR_NORMAL, 8);
    if (VIGetFeatureFlags() & 0x200) {
        windows[1].DrawFrame(windows[1].Width() - 176, 5, 132, 1, item == 4 ? 0x60 : 0x40);
        windows[1].TextBox(sOnOffText[unknown499], windows[1].Width() - 176, 5, 132, 1, VIUICOLOR_NORMAL, 8);
    }

    unsigned short text[256];
    VIString::str8to16(text, 512, "|t ");
    VIString::strcat16(text, 512, UI()->GetString(0x2EE));
    if (VIGetFeatureFlags() & 0x200)
        windows[1].Text(text, 40, 7, VIUICOLOR_NORMAL, 0);
    else
        windows[1].Text(text, 40, 6, VIUICOLOR_NORMAL, 0);
}
