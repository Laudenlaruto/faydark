// The end of a key press in the edit field, scrolling the licence up, and other small window functions. The classes are partial.

enum VIUISoundId { VIUI_SOUND_9 = 9, VIUI_SOUND_11 = 11 };

class VIUI {
public:
    int SoundPlay(VIUISoundId id);
};

class VIScene;

class VIWnd {
public:
    void AddChild(VIWnd *child);

    static VIUI *mUI;

    char pad0[0x1C];
    int shown;                  // 0x1C
};

class VIWndMessage : public VIWnd {
public:
    void Init();
};

class VIWndEula : public VIWnd {
public:
    void Up();

    char pad20[0x614 - 0x20];
    int mLine;                  // 0x614
};

void VIWndEula::Up()
{
    if (mLine > 0) {
        mLine--;
        mUI->SoundPlay(VIUI_SOUND_11);
    } else {
        mUI->SoundPlay(VIUI_SOUND_9);
    }
}

class VIWndDnas : public VIWnd {
public:
    int Init(VIScene *newScene);

    char pad20[0x308 - 0x20];
    VIScene *scene;             // 0x308
    int f30C;
    char pad310[0x498 - 0x310];
    VIWndMessage message;       // 0x498
};

int VIWndDnas::Init(VIScene *newScene)
{
    scene = newScene;
    message.Init();
    VIWnd *window = &message;
    window->shown = 0;
    AddChild(window);
    f30C = -1;
    return 0;
}

extern int sCompactKeyboard;

class VIWndEdit : public VIWnd {
public:
    void OnKeyUp(int key);

    char pad20[0x30 - 0x20];
    int shifted;                // 0x30
    char pad34[0x180 - 0x34];
    int pressed;                // 0x180
};

#ifdef NONMATCHING
// 13/22 aligned.
void VIWndEdit::OnKeyUp(int key)
{
    if (key == pressed)
        pressed = 0;
    if (sCompactKeyboard == 1)
        return;
    if (key >= 136 && key < 140)
        return;
    pressed = 0;
    if (key == 142)
        shifted = 0;
}
#endif
