// Destructors of windows that embed UI windows.

extern "C" void scePrintf(const char *fmt, ...);

class __attribute__((aligned(8))) VIUIWindow {
public:
    ~VIUIWindow();

    char pad[0x170];
};

class VIWndLayout {
public:
    char pad0[0x20];
};

class VIWnd : public VIWndLayout {
public:
    virtual void Dummy();
    virtual ~VIWnd();
    void RemoveChild(VIWnd *child);
};

class VIWndMessage {
public:
    ~VIWndMessage();

    char pad[0x470];
} __attribute__((aligned(8)));

class VIWndReadMessage {
public:
    ~VIWndReadMessage();

    char pad[8];
} __attribute__((aligned(8)));

class VIBattleMusic {
public:
    ~VIBattleMusic();

    char pad[0x20];
};

class VIWndConnect : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndConnect();

    VIWndMessage mMessage;                      // 0x28
    VIUIWindow mWindow;                         // 0x498
    VIUIWindow mWindow2;                        // 0x608
    VIWnd *mChild;                              // 0x778
    char pad77C[0x7C8 - 0x77C];
};

class VIWndOptions : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndOptions();

    VIUIWindow mWindow;                         // 0x28
    VIUIWindow mWindow2;                        // 0x198
    VIUIWindow mWindow3;                        // 0x308
    char pad478[0x4AC - 0x478];
    VIWnd *mChild;                              // 0x4AC
    VIBattleMusic mMusic;                       // 0x4B0
    VIWndMessage mMessage;                      // 0x4D0
};

class VIWndPatcher : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndPatcher();

    VIUIWindow mWindow;                         // 0x28
    VIUIWindow mWindow2;                        // 0x198
    VIUIWindow mWindow3;                        // 0x308
    char pad478[0x498 - 0x478];
    VIWndMessage mMessage;                      // 0x498
    VIWndReadMessage mReadMessage;              // 0x908
};

class VIWndEula : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndEula();
    void Free();

    VIUIWindow mWindow;                         // 0x28
    VIWndMessage mMessage;                      // 0x198
};

class VIWndMcErr : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndMcErr();

    VIUIWindow mWindow;                         // 0x28
};

class VIWndSplash : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndSplash();

    VIUIWindow mWindow;
    char pad198[8];
    VIWndConnect mConnect;
    VIWndOptions mOptions;
    VIWndMessage mMessage;
};

class VIWndDnas : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndDnas();

    VIUIWindow mWindow0;
    VIUIWindow mWindow1;
    char pad308[8];
    VIUIWindow mWindow2;
    char pad480[0x18];
    VIWndMessage mMessage;
};

VIWndSplash::~VIWndSplash()
{
}

VIWndDnas::~VIWndDnas()
{
}

VIWndConnect::~VIWndConnect()
{
    if (mChild) {
        RemoveChild(mChild);
        mChild = 0;
    }
}

VIWndOptions::~VIWndOptions()
{
    if (mChild) {
        RemoveChild(mChild);
        mChild = 0;
    }
}

VIWndPatcher::~VIWndPatcher()
{
}

VIWndEula::~VIWndEula()
{
    Free();
}

VIWndMcErr::~VIWndMcErr()
{
    scePrintf("VIWndMcErr::~VIWndMcErr\n");
}
