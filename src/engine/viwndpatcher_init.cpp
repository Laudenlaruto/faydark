// VIWndPatcher::Init.

class VIWndLayout {
public:
    char pad0[0x1C];
    int f1C;

    void ClearF1C()
    {
        f1C = 0;
    }
};

class VIWnd : public VIWndLayout {
public:
    virtual ~VIWnd();
    void AddChild(VIWnd *child);
};

class VIWndMessage : public VIWnd {
public:
    int Init();

    char pad24[0x470 - 0x24];
};

class VIWndReadMessage : public VIWnd {
public:
    int Init();

    char pad24[0x470 - 0x24];
};

class VIWndPatcher : public VIWnd {
public:
    int Init();

    char pad24[0x478 - 0x24];
    int f478;
    int f47C;
    char pad480[0x498 - 0x480];
    VIWndMessage mMessage;
    VIWndReadMessage mReadMessage;
};

int VIWndPatcher::Init()
{
    f478 = 0;
    mMessage.Init();
    mMessage.ClearF1C();
    AddChild(&mMessage);
    mReadMessage.Init();
    mReadMessage.ClearF1C();
    AddChild(&mReadMessage);
    f47C = 0;
    return 0;
}
