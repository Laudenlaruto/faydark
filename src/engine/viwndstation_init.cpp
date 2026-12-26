// VIWndStationLogin::Init.

class VIVect2I {
public:
    VIVect2I(int a, int b) : x(a), y(b)
    {
    }
    VIVect2I(const VIVect2I &other) : x(other.x), y(other.y)
    {
    }

    int x;
    int y;
};

class VIWnd {
public:
    void AddChild(VIWnd *child);

    char pad0[0x1C];
    int f1C;
    char pad20[0x38 - 0x20];
};

class VIWndEdit : public VIWnd {
public:
    VIWndEdit();

    void SetPosition(VIVect2I position)
    {
        mPosition = position;
    }

    VIVect2I mPosition;
    char pad40[0x1C0 - 0x40];
};

class VIWndStationLogin : public VIWnd {
public:
    int Init();

    char pad38[0x224 - 0x38];
    VIWndEdit *mEdit;
    char pad228[0x398 - 0x228];
    int mState;
};

#ifdef NONMATCHING
// not yet matching: code is 8 bytes shorter than retail
int VIWndStationLogin::Init()
{
    VIWndEdit *edit = new VIWndEdit;
    edit->SetPosition(VIVect2I(0x20, 0xBE));
    mEdit = edit;
    edit->f1C = 0;
    AddChild(edit);
    mState = 2;
    return 0;
}
#endif
