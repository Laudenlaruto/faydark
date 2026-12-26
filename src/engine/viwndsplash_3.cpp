// srs/VIWndSplash.

class VIWndConnect {
public:
    void EndConnect();
    char unknown0[0x1C];
    int f1C;
    void Restart() { EndConnect(); f1C = 0; }
};

class VIWndSplash {
public:
    void RestartConnect();
    char unknown0[0x1A0];
    VIWndConnect connect;
    char unknown1C0[0x984 - 0x1C0];
    int f984;
    char unknown988[0x12C4 - 0x988];
    int f12C4;
};

void VIWndSplash::RestartConnect()
{
    connect.Restart();
    f12C4 = 0;
    f984 = 0;
}
