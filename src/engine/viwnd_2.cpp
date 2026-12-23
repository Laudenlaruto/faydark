// Small accessors of srs/VIWnd_2. The classes are partial: only the members these functions touch.

class VIWnd {
public:
    int GetParent();
    void SetVisible(bool a0);

    char pad0[0x14 - 0x0];
    int f14;
    char pad18[0x1C - 0x18];
    bool f1C;
};

int VIWnd::GetParent()
{
    return f14;
}

void VIWnd::SetVisible(bool a0)
{
    f1C = a0;
}
