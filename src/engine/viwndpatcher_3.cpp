// srs/VIWndPatcher.

class VIWnd {
public:
    void RemoveChild(VIWnd *child);
    char unknown0[0x4];
};

class VIWndMessage : public VIWnd {
public:
    void Free();
    char unknown4[0x470 - 4];
};

class VIWndPatcher : public VIWnd {
public:
    void Free();
    char unknown4[0x498 - 4];
    VIWndMessage message;
    VIWnd child;
};

void VIWndPatcher::Free()
{
    RemoveChild(&child);
    RemoveChild(&message);
    message.Free();
}
