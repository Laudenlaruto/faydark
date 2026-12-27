// VIWndStationLogin::Init.

void *operator new(unsigned int) throw();

class VIVect2I {
public:
    VIVect2I(int a, int b) : x(a), y(b)
    {
    }
    VIVect2I &operator=(const VIVect2I &v)
    {
        x = v.x;
        y = v.y;
        return *this;
    }

    int x;
    int y;
};

class VIWnd {
public:
    void AddChild(VIWnd *child);

    char pad0[0x1C];
    bool f1C;
    char pad20[0x38 - 0x20];
};

class VIWndEdit : public VIWnd {
public:
    VIWndEdit();

    void SetPosition(const VIVect2I &position)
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

// Adds the edit field at (32, 190).
int VIWndStationLogin::Init()
{
    VIWndEdit *edit = new VIWndEdit;
    edit->SetPosition(VIVect2I(0x20, 0xBE));
    mEdit = edit;
    edit->f1C = false;
    AddChild(edit);
    mState = 2;
    return 0;
}
