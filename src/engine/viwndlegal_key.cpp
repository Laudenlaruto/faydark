// Key handling of srs/VIWndLegal: after five seconds, a press of the accept button cuts the
// remaining display time short. The classes are partial.

class VITimer {
public:
    static long GetTime();
};

class VIWndLegal {
public:
    void OnKeyDown(int);

    char pad0[0x28];
    long shownAt;
};

void VIWndLegal::OnKeyDown(int key)
{
    if (key == 0x90) {
        if ((int)(VITimer::GetTime() - shownAt) > 5000)
            shownAt = VITimer::GetTime() - 7000;
    }
}
