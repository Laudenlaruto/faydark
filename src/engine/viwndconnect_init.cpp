// VIWndConnect::Init.

class VIWnd {
public:
    int AddChild(VIWnd *child);
};

class VIWndMessage : public VIWnd {
public:
    void Init();
    void Hide() { f1C = 0; }

    char pad0[0x18];
    int f1C;
    char pad20[0x750 - 0x20];
};

class VIWndConnect : public VIWnd {
public:
    int Init();

    char pad0[0x24];
    VIWndMessage mMessage;
    int f778;
    int f77C;
    int f780;
    int f784;
    char pad788[0x7A4 - 0x788];
    int f7A4;
    int f7A8;
    int f7AC;
};

int VIWndConnect::Init()
{
    f77C = 0;
    f780 = 0;
    f784 = 0;
    f778 = 0;
    f7A4 = 0;
    VIWndMessage *message = &mMessage;
    message->Init();
    message->Hide();
    AddChild(message);
    f7A8 = 0;
    f7AC = 0;
    return 0;
}
