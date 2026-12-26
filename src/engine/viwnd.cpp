// Small accessors of srs/VIWnd. The classes are partial: only the members these functions touch.

class VIWnd {
public:
    void *GetAppPtr();
    void SetAppPtr(void * a0);
    int GetVisible();

    char pad0[0x18 - 0x0];
    void *f18;
    int f1C;
};

void VIWnd::SetAppPtr(void * a0)
{
    f18 = a0;
}

int VIWnd::GetVisible()
{
    return f1C;
}

void *VIWnd::GetAppPtr()
{
    return f18;
}
