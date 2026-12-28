// VIWndSplash: Init. The classes are partial.

class VIScene;

class VIWnd {
public:
    int AddChild(VIWnd *wnd);
    void Hide() { visible = 0; }

    int unknown0[7];
    int visible;                // 0x1C
    int unknown20;
    VIScene *scene;             // 0x24
};

class VIWndConnect : public VIWnd {
public:
    int Init();
    char pad28[2408 - 416 - 40];
};

class VIWndOptions : public VIWnd {
public:
    int Init(VIScene *scene);
    char pad28[4776 - 2408 - 40];
};

class VIWndMessage : public VIWnd {
public:
    int Init();
    char pad28[9640 - 4776 - 40];
};

class VIWndSplash : public VIWnd {
public:
    int Init(VIScene *newScene);

    char pad28[408 - 40];
    int f198;                   // 0x0198
    int f19C;
    VIWndConnect connect;       // 0x01A0
    VIWndOptions options;       // 0x0968
    VIWndMessage message;       // 0x12A8
    int f25A8;                  // 0x25A8
    int f25AC;
    int f25B0;
    int f25B4;
    int f25B8;
    int f25BC;
    int f25C0;
};

int VIWndSplash::Init(VIScene *newScene)
{
    scene = newScene;
    f198 = 0;
    f25C0 = 0;
    connect.Init();
    connect.Hide();
    AddChild(&connect);
    message.Init();
    message.Hide();
    AddChild(&message);
    options.Init(newScene);
    options.Hide();
    AddChild(&options);
    f25AC = 0;
    f25A8 = 0;
    f25B8 = 0;
    f25B0 = 0;
    f25B4 = 0;
    f25BC = 0;
    return 0;
}
