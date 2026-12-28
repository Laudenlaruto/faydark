// VIWndReadMessage: Prev. The classes are partial.

enum VIUISoundId {};

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);
};

class VIWnd {
public:
    char pad0[16800];
    static VIUI *mUI;
};

class VIWndReadMessage : public VIWnd {
public:
    void Prev();

    int index;                  // 0x41A0
};

void VIWndReadMessage::Prev()
{
    if (index > 0) {
        index--;
        mUI->SoundPlay((VIUISoundId)11);
    } else {
        mUI->SoundPlay((VIUISoundId)9);
    }
}
