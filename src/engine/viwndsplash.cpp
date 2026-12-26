// Small accessors of srs/VIWndSplash. The classes are partial: only the members these functions touch.

class VIWndSplash {
public:
    void OnKeyUp(int a0);
    void NotifyDetached();
    void NotifyIspLost();

    char pad0[0x25B0 - 0x0];
    int f25B0;
    int f25B4;
};

void VIWndSplash::OnKeyUp(int a0)
{
}

void VIWndSplash::NotifyDetached()
{
    f25B4 = 0;
    f25B0 = 1;
}

void VIWndSplash::NotifyIspLost()
{
    f25B0 = 0;
    f25B4 = 1;
}
