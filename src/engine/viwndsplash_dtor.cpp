// VIWndSplash and VIWndDnas destructors.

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
};

class VIWndConnect {
public:
    ~VIWndConnect();

    char pad[0x7C8];
};

class VIWndOptions {
public:
    ~VIWndOptions();

    char pad[0x940];
};

class VIWndMessage {
public:
    ~VIWndMessage();

    char pad[0x10];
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
