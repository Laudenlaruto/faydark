// VIWndPatcher message popup.

enum VIUISoundId { SOUND_15 = 15 };

class VIUI {
public:
    void SoundPlay(VIUISoundId id);
};

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool focus);
    static VIUI *mUI;

    char pad0[0x1C];
    int f1C;
    char pad20[0x478 - 0x20];
};

class VIWndPatcher : public VIWnd {
public:
    void ShowPatchMessage();

    int f478;
    char pad47C[0x908 - 0x47C];
    VIWnd mMessage;
};

#ifdef NONMATCHING
// matches only with -G0 (retail engine uses no gp-relative access)
void VIWndPatcher::ShowPatchMessage()
{
    f478 = 1;
    VIWnd *message = &mMessage;
    message->f1C = 1;
    SetFocus(message, true);
    mUI->SoundPlay(SOUND_15);
}
#endif
