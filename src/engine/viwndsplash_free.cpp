// VIWndSplash: Free. The classes are partial.

class VIWnd {
public:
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

class VIWndOptions : public VIWnd {
public:
    void Free();
};

class VIWndSplash : public VIWnd {
public:
    void Free();

    char pad24[416 - 36];
    char connect[2408 - 416];   // 0x01A0
    char options[4776 - 2408];  // 0x0968
    char message[4];            // 0x12A8
};

void VIWndSplash::Free()
{
    RemoveChild((VIWnd *)options);
    ((VIWndOptions *)options)->Free();
    RemoveChild((VIWnd *)message);
    ((VIWndMessage *)message)->Free();
    RemoveChild((VIWnd *)connect);
    ((VIWndConnect *)connect)->Free();
}
