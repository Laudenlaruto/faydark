// VIWndOptions: moving through its pages, and saving. The classes are partial.
class VIVect2I {
public:
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

enum VIUISoundId {};
class VIScene;

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);
};

class VIUIWindow {
public:
    void ResetTickPulse();

    int f0, f4, f8;
    VIVect2I middle;            // 0x0C
    char pad14[368 - 20];
};

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool now);
    void AddChild(VIWnd *wnd);
    void RemoveChild(VIWnd *wnd);

    static VIUI *mUI;

    int unknown0[5];
    VIWnd *parent;              // 0x14
    int f18;
    int visible;                // 0x1C
    int f20;
};

class VIWndMessage : public VIWnd {
public:
    int Init();
};

class VIBattleMusic {
public:
    int Init(VIScene *scene);

    int f0[4];
    float volume;               // 0x10
    int f14[3];
};

class VIGameOptions {
public:
    int Save();
};

VIGameOptions *VIGetGameOptions();
int VIMemCardStatus(int *port);
unsigned int VIGetFeatureFlags();
void McErr(VIWnd *wnd, const VIVect2I &at, int error);
void McErrSetMode(int mode);
extern int sBattleMusicText;

class VIWndOptions : public VIWnd {
public:
    int SaveAndExit();
    void Prev();
    void Next();
    int Init(VIScene *scene);

    int f24;
    VIUIWindow window;          // 0x028
    char pad198[1144 - 408];
    int page;                   // 0x478: -1 for none
    int item;                   // 0x47C
    char pad480[1180 - 1152];
    int cursor;                 // 0x49C
    int noCard;                 // 0x4A0
    int f4A4;
    int saveFailed;             // 0x4A8
    VIWnd *child;               // 0x4AC
    VIBattleMusic music;        // 0x4B0
    VIWndMessage message;       // 0x4D0
};

int VIWndOptions::SaveAndExit()
{
    if (VIMemCardStatus(0) != 0) {
        noCard = 1;
        McErr(this, VIVect2I(window.middle), 4);
        McErrSetMode(1);
        return -1;
    }
    if (VIGetGameOptions()->Save() < 0) {
        saveFailed = 1;
        return -1;
    }
    visible = 0;
    SetFocus(parent, true);
    return 0;
}

void VIWndOptions::Prev()
{
    if (page == -1) {
        if (cursor > 0) {
            cursor--;
            window.ResetTickPulse();
            mUI->SoundPlay((VIUISoundId)11);
        } else {
            mUI->SoundPlay((VIUISoundId)9);
        }
    } else {
        if (item > 0) {
            item--;
            window.ResetTickPulse();
            mUI->SoundPlay((VIUISoundId)11);
        } else {
            mUI->SoundPlay((VIUISoundId)9);
        }
    }
}

#ifdef NONMATCHING
// 56/62: retail keeps the old number for the test.
void VIWndOptions::Next()
{
    if (page == -1) {
        int old = cursor;
        cursor = old + 1;
        if (old < 3) {
            window.ResetTickPulse();
            mUI->SoundPlay((VIUISoundId)11);
        } else {
            mUI->SoundPlay((VIUISoundId)9);
        }
    } else {
        int last[3] = { 2, 3, 3 };
        if (VIGetFeatureFlags() & 0x100)
            last[1] = 4;
        if (item < last[page]) {
            item++;
            window.ResetTickPulse();
            mUI->SoundPlay((VIUISoundId)11);
        } else {
            mUI->SoundPlay((VIUISoundId)9);
        }
    }
}
#endif

int VIWndOptions::Init(VIScene *scene)
{
    VIBattleMusic *battle = &music;
    VIWndMessage *box = &message;
    cursor = 0;
    f24 = 0;
    sBattleMusicText = 0;
    battle->Init(scene);
    battle->volume = 0.02f;
    if (child) {
        RemoveChild(child);
        child = 0;
    }
    box->Init();
    box->visible = 0;
    AddChild(box);
    return 0;
}
