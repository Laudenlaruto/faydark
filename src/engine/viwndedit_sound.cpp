// VIWndEdit action sounds.

enum VIUISoundId { SOUND_9 = 9, SOUND_11 = 11 };

class VIUI {
public:
    int SoundPlay(VIUISoundId id);
};

class VIWnd {
public:
    static VIUI *mUI;
};

class VIWndEdit : public VIWnd {
public:
    void PlayActionSound(bool ok);
};

void VIWndEdit::PlayActionSound(bool ok)
{
    mUI->SoundPlay(ok ? SOUND_11 : SOUND_9);
}
