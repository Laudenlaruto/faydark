// Scrolling up with a click sound.

enum VIUISoundId { SOUND_9 = 9, SOUND_11 = 11 };

class VIUI {
public:
    void SoundPlay(VIUISoundId id);
};

class VIWnd {
public:
    static VIUI *mUI;
};

class VIWndReadMessage : public VIWnd {
public:
    void Prev();

    char pad[0x419C];
    int mPage;
};

class VIWndEula : public VIWnd {
public:
    void Up();

    char pad[0x610];
    int mLine;
};

#ifdef NONMATCHING
// matches only with -G0 (retail engine uses no gp-relative access)
void VIWndReadMessage::Prev()
{
    if (mPage > 0) {
        mPage--;
        mUI->SoundPlay(SOUND_11);
    } else {
        mUI->SoundPlay(SOUND_9);
    }
}
#endif

#ifdef NONMATCHING
// matches only with -G0 (retail engine uses no gp-relative access)
void VIWndEula::Up()
{
    if (mLine > 0) {
        mLine--;
        mUI->SoundPlay(SOUND_11);
    } else {
        mUI->SoundPlay(SOUND_9);
    }
}
#endif
