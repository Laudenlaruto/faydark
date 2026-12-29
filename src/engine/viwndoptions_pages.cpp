// VIWndOptions: its keys and messages, changing the options, and three of its pages. The classes are partial.
#define VIUIWINDOW_HSCROLL
#define VIUI_SOUNDDEVICE
#include "viuiwindow.h"

static inline float smaller(float a, float b) { if (a < b) return a; return b; }
static inline float larger(float a, float b) { if (a >= b) return a; return b; }

enum VISOUNDCLASS { VISOUNDCLASS_0, VISOUNDCLASS_1 };

class VISoundDevice {
public:
    void SetSoundClassVolume(VISOUNDCLASS soundClass, float volume);
    void SetOutputMode(int mode);
};

class VIBattleMusic {
public:
    void Unload();

    int unknown0[8];
};

class VIGameOptions {
public:
    int CameraType() const { return cameraType; }
    int Music() const { return music; }
    int Output() const { return output; }
    int Setting92() const { return !unknown92; }
    void SetCameraType(int type) { cameraType = type; }

    char unknown0[4];
    unsigned char music;        // 0x04
    unsigned char output;       // 0x05
    unsigned char cameraType;   // 0x06
    unsigned char cameraAxis;   // 0x07
    float musicVolume;          // 0x08
    float effectVolume;         // 0x0C
    char unknown10[0x91 - 0x10];
    unsigned char compactKeyboard;  // 0x91
    unsigned char unknown92;
    unsigned char unknown93;
    unsigned char unknown94;
    unsigned char autoAttack;   // 0x95
    unsigned char unknown96;
    unsigned char unknown97;
};

VIGameOptions *VIGetGameOptions();
unsigned int VIGetFeatureFlags();
VIWnd *McErrWnd();

extern const unsigned short *sBattleMusicText[10];
extern const unsigned short *sSoundOutputText[2];
extern const unsigned short *sOnOffText[2];

class VIWndOptions : public VIWnd {
public:
    virtual ~VIWndOptions();
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);

    void DrawMainMenu();
    void DrawGameOptions();
    void DrawSoundOptions();
    void Prev();
    void Next();
    void Decrement();
    void Increment();
    int Select();
    int Back();

    int unknown24;
    VIUIWindow windows[3];      // 0x028
    int page;                   // 0x478: -1 for none
    int item;                   // 0x47C
    int help;                   // 0x480
    int oldCameraType;          // 0x484: the options as they were
    unsigned char oldCameraAxis;    // 0x488
    unsigned char oldMusic;
    unsigned char oldOutput;
    float oldMusicVolume;       // 0x48C
    float oldEffectVolume;      // 0x490
    unsigned char oldCompactKeyboard;   // 0x494
    unsigned char oldSetting92;
    unsigned char setting93;    // 0x496: taken over when the options are saved
    unsigned char setting94;
    unsigned char autoAttack;   // 0x498
    unsigned char setting97;
    int cursor;                 // 0x49C
    int noCard;                 // 0x4A0
    int saving;                 // 0x4A4: frames until the options are saved
    int saveFailed;             // 0x4A8
    VIWnd *child;               // 0x4AC
    VIBattleMusic music;        // 0x4B0
    VIWndMessage message;       // 0x4D0
};

void VIWndOptions::OnKeyDown(int key)
{
    VIGameOptions *options = VIGetGameOptions();
    if (noCard || saving)
        return;
    if (saveFailed) {
        if (key == 13 || key == 134) {
            saving = 0;
            saveFailed = 0;
        }
        return;
    }
    switch (key) {
    case 19:
    case 138:
        Prev();
        break;
    case 20:
    case 139:
        Next();
        break;
    case 17:
    case 136:
        Decrement();
        break;
    case 18:
    case 137:
        Increment();
        break;
    case 13:
    case 134:
        if (Select() == 1) {
            message.Setup(UI()->GetString(1633), UI()->GetString(1634), (VIMESSAGEPROMPT)2, windows[0].Middle(), 300);
            message.Show();
            SetFocus(&message, true);
        }
        break;
    case 27:
    case 132:
        if (Back() == 1) {
            options->SetCameraType(oldCameraType);
            options->cameraAxis = oldCameraAxis;
            options->music = oldMusic;
            options->output = oldOutput;
            options->musicVolume = oldMusicVolume;
            options->effectVolume = oldEffectVolume;
            options->compactKeyboard = oldCompactKeyboard;
            options->unknown92 = !oldSetting92;
            UI()->soundDevice->SetSoundClassVolume(VISOUNDCLASS_0, options->musicVolume);
            UI()->soundDevice->SetSoundClassVolume(VISOUNDCLASS_1, options->effectVolume);
            Hide();
            SetFocus(parent, true);
        }
        break;
    }
}

void VIWndOptions::OnMessage(VIWnd *from, int message, int value, int extra)
{
    VIGameOptions *options = VIGetGameOptions();
    switch (message) {
    case 295:
        if ((VIWnd *)extra == this && (VIWnd *)value != McErrWnd() && (VIWnd *)value != &this->message) {
            windows[0].Close(true);
            windows[0].Init(UI(), VIVect2I(0, 0), VIVect2I(320, 246), 300, 7, 0);
            windows[0].Open(false);
            windows[0].SetTitle(UI()->GetString(788));
            this->message.Hide();
            oldCameraType = options->cameraType;
            oldCameraAxis = options->cameraAxis;
            oldMusic = options->music;
            oldOutput = options->output;
            oldMusicVolume = options->musicVolume;
            oldEffectVolume = options->effectVolume;
            oldCompactKeyboard = options->compactKeyboard;
            oldSetting92 = !options->unknown92;
            setting93 = !options->unknown93;
            setting94 = !options->unknown94;
            autoAttack = options->autoAttack;
            setting97 = options->unknown97;
            cursor = 0;
            page = -1;
            help = -1;
            noCard = 0;
            saving = 0;
            saveFailed = 0;
            if (child) {
                RemoveChild(child);
                child = 0;
            }
        }
        if ((VIWnd *)value == this && (VIWnd *)extra != McErrWnd())
            music.Unload();
        break;
    case 307:
        SetFocus(this, true);
        if (from == &this->message && value == 0) {
            options->unknown93 = !setting93;
            options->unknown94 = !setting94;
            options->autoAttack = autoAttack;
            options->unknown97 = setting97;
            saving = 4;
        }
        break;
    case 0x1104:
        SetFocus(from, true);
        break;
    case 0x1100:
        AddChild(from);
        child = McErrWnd();
        break;
    case 0x1102:
        child = from;
        break;
    case 0x1106:
        SetFocus(this, true);
        noCard = 0;
        switch (value) {
        case 0:
            Hide();
            SetFocus(parent, true);
            break;
        case 1:
            saving = 4;
            break;
        }
        break;
    case 259:
        break;
    default:
        VIWnd::OnMessage(from, message, value, extra);
        break;
    }
}

void VIWndOptions::Next()
{
    if (page == -1) {
        if (cursor < 3) {
            cursor++;
            windows[0].ResetTickPulse();
            UI()->SoundPlay(VIUISOUND_KEY);
        } else {
            UI()->SoundPlay(VIUISOUND_NO);
        }
    } else {
        int last[3] = { 2, 3, 3 };
        if (VIGetFeatureFlags() & 0x100)
            last[1] = 4;
        if (item < last[page]) {
            item++;
            windows[0].ResetTickPulse();
            UI()->SoundPlay(VIUISOUND_KEY);
        } else {
            UI()->SoundPlay(VIUISOUND_NO);
        }
    }
}

void VIWndOptions::Decrement()
{
    VIGameOptions *options = VIGetGameOptions();
    int tracks = VIGetFeatureFlags() & 0x100 ? 10 : 3;
    switch (help) {
    case 0:
        options->cameraType = options->cameraType != 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 1:
        options->cameraAxis = !options->cameraAxis;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 2:
        options->music = (options->music + tracks - 1) % tracks;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 3:
        if (options->musicVolume > 0.0f) {
            options->musicVolume = larger(options->musicVolume - 0.1f, 0.0f);
            UI()->SoundPlay(VIUISOUND_KEY);
        } else {
            UI()->SoundPlay(VIUISOUND_NO);
        }
        UI()->soundDevice->SetSoundClassVolume(VISOUNDCLASS_0, options->musicVolume);
        break;
    case 4:
        if (options->effectVolume > 0.0f) {
            options->effectVolume = larger(options->effectVolume - 0.1f, 0.0f);
            UI()->SoundPlay(VIUISOUND_KEY);
        } else {
            UI()->SoundPlay(VIUISOUND_NO);
        }
        UI()->soundDevice->SetSoundClassVolume(VISOUNDCLASS_1, options->effectVolume);
        break;
    case 5:
        options->output ^= 1;
        UI()->soundDevice->SetOutputMode(options->Output() != 0);
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 6:
        options->compactKeyboard ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 7:
        options->unknown92 = !options->unknown92;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 8:
        setting93 ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 9:
        setting94 ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 10:
        autoAttack ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 11:
        setting97 ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    }
    if (options->musicVolume < 0.05f)
        options->musicVolume = 0.0f;
    if (options->effectVolume < 0.05f)
        options->effectVolume = 0.0f;
}

void VIWndOptions::Increment()
{
    VIGameOptions *options = VIGetGameOptions();
    int tracks = VIGetFeatureFlags() & 0x100 ? 10 : 3;
    switch (help) {
    case 0:
        options->cameraType = options->cameraType != 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 1:
        options->cameraAxis = !options->cameraAxis;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 2:
        options->music = (options->music + 1) % tracks;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 3:
        if (options->musicVolume < 1.0f) {
            options->musicVolume = smaller(options->musicVolume + 0.1f, 1.0f);
            UI()->SoundPlay(VIUISOUND_KEY);
        } else {
            UI()->SoundPlay(VIUISOUND_NO);
        }
        UI()->soundDevice->SetSoundClassVolume(VISOUNDCLASS_0, options->musicVolume);
        break;
    case 4:
        if (options->effectVolume < 1.0f) {
            options->effectVolume = smaller(options->effectVolume + 0.1f, 1.0f);
            UI()->SoundPlay(VIUISOUND_KEY);
        } else {
            UI()->SoundPlay(VIUISOUND_NO);
        }
        UI()->soundDevice->SetSoundClassVolume(VISOUNDCLASS_1, options->effectVolume);
        break;
    case 5:
        options->output ^= 1;
        UI()->soundDevice->SetOutputMode(options->Output() != 0);
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 6:
        options->compactKeyboard ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 7:
        options->unknown92 = !options->unknown92;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 8:
        setting93 ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 9:
        setting94 ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 10:
        autoAttack ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    case 11:
        setting97 ^= 1;
        UI()->SoundPlay(VIUISOUND_KEY);
        break;
    }
    if (options->musicVolume > 0.95f)
        options->musicVolume = 1.0f;
    if (options->effectVolume > 0.95f)
        options->effectVolume = 1.0f;
}

int VIWndOptions::Select()
{
    if (page == -1) {
        UI()->SoundPlay(VIUISOUND_BACK);
        item = 0;
        switch (cursor) {
        case 0:
            page = 0;
            windows[1].Close(true);
            windows[1].Init(UI(), VIVect2I(0, 0), windows[0].Middle(), 440, 6, 0);
            windows[1].Open(false);
            windows[1].SetTitle("");
            break;
        case 1:
            page = 1;
            windows[1].Close(true);
            if (VIGetFeatureFlags() & 0x200)
                windows[1].Init(UI(), VIVect2I(0, 0), windows[0].Middle(), 440, 8, 0);
            else
                windows[1].Init(UI(), VIVect2I(0, 0), windows[0].Middle(), 440, 7, 0);
            windows[1].Open(false);
            windows[1].SetTitle("");
            break;
        case 2:
            page = 2;
            windows[1].Close(true);
            windows[1].Init(UI(), VIVect2I(0, 0), windows[0].Middle(), 440, 7, 0);
            windows[1].Open(false);
            windows[1].SetTitle("");
            break;
        case 3:
            return 1;
        }
    } else {
        UI()->SoundPlay(VIUISOUND_NO);
    }
    return 0;
}

void VIWndOptions::DrawMainMenu()
{
    unsigned short text[256];
    help = -1;
    windows[0].Draw();
    if (cursor == 0)
        VIString::str8to16(text, sizeof(text), "|q");
    else
        text[0] = 0;
    VIString::strcat16(text, sizeof(text), UI()->GetString(773));
    if (cursor == 0)
        VIString::strcat16(text, sizeof(text), "|w");
    windows[0].TextBox(text, 40, 1, windows[0].Width() - 80, 1, cursor == 0 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 8);
    if (cursor == 1)
        VIString::str8to16(text, sizeof(text), "|q");
    else
        text[0] = 0;
    VIString::strcat16(text, sizeof(text), UI()->GetString(778));
    if (cursor == 1)
        VIString::strcat16(text, sizeof(text), "|w");
    windows[0].TextBox(text, 40, 2, windows[0].Width() - 80, 1, cursor == 1 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 8);
    if (cursor == 2)
        VIString::str8to16(text, sizeof(text), "|q");
    else
        text[0] = 0;
    VIString::strcat16(text, sizeof(text), UI()->GetString(800));
    if (cursor == 2)
        VIString::strcat16(text, sizeof(text), "|w");
    windows[0].TextBox(text, 40, 3, windows[0].Width() - 80, 1, cursor == 2 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 8);
    if (cursor == 3)
        VIString::str8to16(text, sizeof(text), "|q");
    else
        text[0] = 0;
    VIString::strcat16(text, sizeof(text), UI()->GetString(482));
    if (cursor == 3)
        VIString::strcat16(text, sizeof(text), "|w");
    windows[0].TextBox(text, 40, 4, windows[0].Width() - 80, 1, cursor == 3 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 8);
    VIString::str8to16(text, sizeof(text), "|x ");
    VIString::strcat16(text, sizeof(text), UI()->GetString(212));
    VIString::strcat16(text, sizeof(text), "   |t ");
    VIString::strcat16(text, sizeof(text), UI()->GetString(753));
    windows[0].Text(text, 40, 6, VIUICOLOR_NORMAL, 0);
}

void VIWndOptions::DrawGameOptions()
{
    VIGameOptions *options = VIGetGameOptions();
    switch (item) {
    case 0:
        help = 8;
        break;
    case 1:
        help = 9;
        break;
    case 2:
        help = 7;
        break;
    }
    windows[1].Draw();
    windows[1].TextBox(UI()->GetString(738), 40, 1, windows[1].Width() - 80, 1, item == 0 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(739), 40, 2, windows[1].Width() - 80, 1, item == 1 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(759), 40, 3, windows[1].Width() - 80, 1, item == 2 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TickR(36, item + 1, true);
    windows[1].DrawFrame(windows[1].Width() - 176, 1, 132, 1, item == 0 ? 0x60 : 0x40);
    windows[1].TextBox(sOnOffText[setting93], windows[1].Width() - 176, 1, 132, 1, VIUICOLOR_NORMAL, 8);
    windows[1].DrawFrame(windows[1].Width() - 176, 2, 132, 1, item == 1 ? 0x60 : 0x40);
    windows[1].TextBox(sOnOffText[setting94], windows[1].Width() - 176, 2, 132, 1, VIUICOLOR_NORMAL, 8);
    windows[1].DrawFrame(windows[1].Width() - 176, 3, 132, 1, item == 2 ? 0x60 : 0x40);
    windows[1].TextBox(sOnOffText[options->Setting92()], windows[1].Width() - 176, 3, 132, 1, VIUICOLOR_NORMAL, 8);
    unsigned short text[256];
    VIString::str8to16(text, sizeof(text), "|t ");
    VIString::strcat16(text, sizeof(text), UI()->GetString(750));
    windows[1].Text(text, 40, 5, VIUICOLOR_NORMAL, 0);
}

void VIWndOptions::DrawSoundOptions()
{
    VIGameOptions *options = VIGetGameOptions();
    switch (item) {
    case 0:
        help = 2;
        break;
    case 1:
        help = 3;
        break;
    case 2:
        help = 4;
        break;
    case 3:
        help = 5;
        break;
    }
    windows[1].Draw();
    windows[1].TextBox(UI()->GetString(751), 40, 1, windows[1].Width() - 80, 1, item == 0 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(772), 40, 2, windows[1].Width() - 80, 1, item == 1 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(782), 40, 3, windows[1].Width() - 80, 1, item == 2 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TextBox(UI()->GetString(801), 40, 4, windows[1].Width() - 80, 1, item == 3 ? VIUICOLOR_SELECTED : VIUICOLOR_NORMAL, 0);
    windows[1].TickR(36, item + 1, true);
    windows[1].DrawFrame(windows[1].Width() - 176, 1, 132, 1, item == 0 ? 0x60 : 0x40);
    windows[1].TextBox(sBattleMusicText[options->Music()], windows[1].Width() - 176, 1, 132, 1, VIUICOLOR_NORMAL, 8);
    windows[1].DrawHScroll(windows[1].Width() - 180, 2, 140, options->musicVolume, item == 1 ? 0x20 : 0);
    windows[1].DrawHScroll(windows[1].Width() - 180, 3, 140, options->effectVolume, item == 2 ? 0x20 : 0);
    windows[1].DrawFrame(windows[1].Width() - 176, 4, 132, 1, item == 3 ? 0x60 : 0x40);
    windows[1].TextBox(sSoundOutputText[options->Output()], windows[1].Width() - 176, 4, 132, 1, VIUICOLOR_NORMAL, 8);
    unsigned short text[256];
    VIString::str8to16(text, sizeof(text), "|t ");
    VIString::strcat16(text, sizeof(text), UI()->GetString(750));
    windows[1].Text(text, 40, 6, VIUICOLOR_NORMAL, 0);
}
