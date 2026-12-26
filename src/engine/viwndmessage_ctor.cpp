// Constructors of windows that embed UI windows.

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
    char pad3E4[0x478 - 0x3E4];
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
    int f610;
};

VIWndMessage::VIWndMessage()
{
}

VIWndReadMessage::VIWndReadMessage()
{
    f198 = 0;
    f41A4 = 1;
}

VIWndEula::VIWndEula()
{
    f610 = 0;
}
