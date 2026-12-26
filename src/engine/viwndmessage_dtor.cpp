// VIWndMessage, VIWndReadMessage and VIWndStationLogin destructors.

class __attribute__((aligned(8))) VIUIWindow {
public:
    ~VIUIWindow();

    char pad[0x200];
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

class VIWndMessage : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndMessage();

    VIUIWindow mWindow;
};

class VIWndReadMessage : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndReadMessage();
    void Clear();

    VIUIWindow mWindow;
};

class VIWndStationLogin : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndStationLogin();

    char pad28[0x200];
    VIUIWindow mWindow;
};

VIWndMessage::~VIWndMessage()
{
}

VIWndReadMessage::~VIWndReadMessage()
{
    Clear();
}

VIWndStationLogin::~VIWndStationLogin()
{
}
