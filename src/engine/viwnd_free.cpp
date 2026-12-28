// Windows that give back what they made: VIWndOptions; and VIWndStationLogin's constructor. The classes are
// partial.

extern "C" char *strcpy(char *to, const char *from);

class VIWnd {
public:
    VIWnd();
    void RemoveChild(VIWnd *child);

    char pad0[20];
    VIWnd *parent;              // 0x14
    char pad18[32 - 24];
    virtual ~VIWnd();           // vtable at 0x20
};

class VIWndMessage : public VIWnd {
public:
    void Free();
};

class VIWndConnect : public VIWnd {
public:
    void Free();
};

class VIBattleMusic {
public:
    void Free();
};

class VIWndOptions : public VIWnd {
public:
    void Free();

    char pad24[1196 - 36];
    VIWnd *dialog;              // 0x4AC
    VIBattleMusic music;        // 0x4B0
    char pad4B1[1232 - 1201];
    char message[4];            // 0x4D0
};

void VIWndOptions::Free()
{
    VIWndMessage *box = (VIWndMessage *)message;
    if (box->parent == this) {
        RemoveChild(box);
        box->Free();
    }
    if (dialog) {
        RemoveChild(dialog);
        dialog = 0;
    }
    music.Free();
}

class VIUIWindow {
public:
    VIUIWindow();

    int unknown;
};

class VIWndStationLogin : public VIWnd {
public:
    VIWndStationLogin();
    virtual ~VIWndStationLogin();

    char name[256];             // 0x024
    char password[256];         // 0x124
    int f224;                   // 0x224
    VIUIWindow window;          // 0x228
};

VIWndStationLogin::VIWndStationLogin()
{
    f224 = 0;
    strcpy(name, "joe");
    strcpy(password, "schmoe");
}
