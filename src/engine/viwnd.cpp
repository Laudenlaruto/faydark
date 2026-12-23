// Small accessors of srs/VIWnd. The classes are partial: only the members these functions touch.

class VIWnd {
public:
    void SetAppPtr(void * a0);

    char pad0[0x18 - 0x0];
    void *f18;
};

void VIWnd::SetAppPtr(void * a0)
{
    f18 = a0;
}
