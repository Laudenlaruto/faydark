// VIWndEdit action sounds.

enum VIUISoundId { SOUND_9 = 9, SOUND_11 = 11 };

class VIUI {
public:
    void SoundPlay(VIUISoundId id);
};

class VIWnd {
public:
    static VIUI *mUI;
};

class VIWndEdit : public VIWnd {
public:
    void PlayActionSound(bool ok);
};

#ifdef NONMATCHING
// conditional move operands differ
void VIWndEdit::PlayActionSound(bool ok)
{
    VIUISoundId id = SOUND_11;
    if (!ok) {
        id = SOUND_9;
    }
    mUI->SoundPlay(id);
}
#endif
