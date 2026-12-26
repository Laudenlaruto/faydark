// srs/VIWndLegal.

class VITimer {
public:
    static long GetTime();
};

class VIWnd;

class VIWndLegal {
public:
    void OnMessage(VIWnd *sender, int message, int param1, int param2);
    char unknown0[0x28];
    long time;
};

void VIWndLegal::OnMessage(VIWnd *sender, int message, int param1, int param2)
{
    if (message == 0x127 && param2 == (int)this)
        time = VITimer::GetTime();
}
