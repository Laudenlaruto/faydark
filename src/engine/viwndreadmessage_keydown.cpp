// srs/VIWndReadMessage: paging through the message.

enum VIUISoundId { VIUISOUND_NONE, VIUISOUND_BACK = 8 };

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);
};

class VIWnd {
public:
    int SetFocus(VIWnd *wnd, bool focus);

    static VIUI *mUI;

    char pad0[0x14];
    VIWnd *parent;                  // 0x14
    int unknown18;
    int visible;                    // 0x1C
};

class VIWndReadMessage : public VIWnd {
public:
    void OnKeyDown(int key);
    void Prev();
    void Next();
};

void VIWndReadMessage::OnKeyDown(int key)
{
    switch (key) {
    case 0x8A:
        Prev();
        break;
    case 0x8B:
        Next();
        break;
    case 0x84:
        mUI->SoundPlay(VIUISOUND_BACK);
        visible = 0;
        SetFocus(parent, true);
        break;
    }
}
