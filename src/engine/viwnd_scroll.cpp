// Scrolling down in the licence and message windows.

enum VIUISoundId { VIUI_SOUND_9 = 9, VIUI_SOUND_11 = 11 };

class VIUI {
public:
    void SoundPlay(VIUISoundId id);
};

class VIWnd {
public:
    static VIUI *mUI;
};

class VIWndEula : public VIWnd {
public:
    void Down();

    char pad0[0x610];
    int mLine;
    char pad618[0x2618 - 0x618];
    int mLineCount;
};

class VIWndReadMessage : public VIWnd {
public:
    void Next();

    char pad0[0x4198];
    int mLineCount;
    int mLine;
};

void VIWndEula::Down()
{
    if (mLine < mLineCount - 0x11) {
        mLine++;
        mUI->SoundPlay(VIUI_SOUND_11);
    } else {
        mUI->SoundPlay(VIUI_SOUND_9);
    }
}

void VIWndReadMessage::Next()
{
    if (mLine < mLineCount - 7) {
        mLine++;
        mUI->SoundPlay(VIUI_SOUND_11);
    } else {
        mUI->SoundPlay(VIUI_SOUND_9);
    }
}
