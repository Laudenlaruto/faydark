// Constructors of windows that embed UI windows.

extern "C" void scePrintf(const char *fmt, ...);

class VIWnd {
public:
    VIWnd();

    char pad0[0x1C];
    int f1C;
    virtual void OnDrawSelf();
};

class VIUIWindow {
public:
    VIUIWindow();

    char pad[0x170];
} __attribute__((aligned(8)));

struct VIWndPair {
    int a;
    int b;
    VIWndPair() : a(0), b(0) {}
};

class VIWndMessage : public VIWnd {
public:
    VIWndMessage();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;
    char pad198[0x3DC - 0x198];
    VIWndPair mPair;
    char pad3E4[0x470 - 0x3E4];
};

class VIWndReadMessage : public VIWnd {
public:
    VIWndReadMessage();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;
    int f198;
    char pad19C[0x41A4 - 0x19C];
    int f41A4;
};

class VIWndEula : public VIWnd {
public:
    VIWndEula();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;
    VIWndMessage mMessage;
    char pad608[0x610 - 0x608];
    int f610;
};

class VIWndConnect {
public:
    VIWndConnect();

    char pad[0x968 - 0x1A0];
} __attribute__((aligned(8)));

class VIBattleMusic {
public:
    VIBattleMusic();

    char pad[0x20];
};

class VIWndOptions : public VIWnd {
public:
    VIWndOptions();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;                         // 0x28
    VIUIWindow mWindow2;                        // 0x198
    VIUIWindow mWindow3;                        // 0x308
    int mPage;                                  // 0x478
    char pad47C[0x4AC - 0x47C];
    int f4AC;                                   // 0x4AC
    VIBattleMusic mMusic;                       // 0x4B0
    VIWndMessage mMessage;                      // 0x4D0
};

class VIWndSplash : public VIWnd {
public:
    VIWndSplash();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;                         // 0x28
    char pad198[0x1A0 - 0x198];
    VIWndConnect mConnect;                      // 0x1A0
    VIWndOptions mOptions;                      // 0x968
    VIWndMessage mMessage;                      // 0x12A8
};

class VIWndDnas : public VIWnd {
public:
    VIWndDnas();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;                         // 0x28
    VIUIWindow mWindow2;                        // 0x198
    int f308;
    VIUIWindow mWindow3;                        // 0x310
    char pad480[0x498 - 0x480];
    VIWndMessage mMessage;                      // 0x498
};

class VIWndPatcher : public VIWnd {
public:
    VIWndPatcher();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;                         // 0x28
    VIUIWindow mWindow2;                        // 0x198
    VIUIWindow mWindow3;                        // 0x308
    char pad478[0x498 - 0x478];
    VIWndMessage mMessage;                      // 0x498
    VIWndReadMessage mReadMessage;              // 0x908
};

class VIWndMcErr : public VIWnd {
public:
    VIWndMcErr();
    virtual void OnDrawSelf();

    VIUIWindow mWindow;                         // 0x28
    char pad198[0x1A4 - 0x198];
    VIWndPair mPair;                            // 0x1A4
};

VIWndEula::VIWndEula()
{
    f610 = 0;
}

VIWndSplash::VIWndSplash()
{
}

VIWndDnas::VIWndDnas()
{
}

VIWndPatcher::VIWndPatcher()
{
}

VIWndMcErr::VIWndMcErr()
{
    scePrintf("VIWndMcErr::VIWndMcErr\n");
}

VIWndOptions::VIWndOptions()
{
    f4AC = 0;
}

VIWndMessage::VIWndMessage()
{
}

VIWndReadMessage::VIWndReadMessage()
{
    f198 = 0;
    f41A4 = 1;
}
