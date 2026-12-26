// srs/VIWndConnect.

extern "C" int ezNetCtlDownInterface(int id);

class VIWnd {
public:
    void RemoveChild(VIWnd *child);
};

class VIWndMessage : public VIWnd {
public:
    void Free();
};

class VIWndConnect : public VIWnd {
public:
    void EndConnect();
    void Free();
    char unknown0[0x28 - 1];
    VIWndMessage message;
    char unknown29[0x780 - 0x29];
    int f780;
    int f784;
};

void VIWndConnect::EndConnect()
{
    ezNetCtlDownInterface(0);
    f780 = 0;
    f784 = 0;
}
