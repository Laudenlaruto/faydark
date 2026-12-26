// Small accessors of srs/VIWndOptions. The classes are partial: only the members these functions touch.

enum VIUISoundId { VIUI_SOUND_8 = 8 };

class VIUI {
public:
    void SoundPlay(VIUISoundId id);
};

class VIWnd {
public:
    static VIUI *mUI[];
};

class VIWndOptions : public VIWnd {
public:
    void OnKeyUp(int a0);
    int Back();

    char pad0[0x474];
    int mPage;
};

void VIWndOptions::OnKeyUp(int a0)
{
}

int VIWndOptions::Back()
{
    if (mPage >= 0) {
        mPage = -1;
        mUI[0]->SoundPlay(VIUI_SOUND_8);
        return 0;
    }
    mUI[0]->SoundPlay(VIUI_SOUND_8);
    return 1;
}
