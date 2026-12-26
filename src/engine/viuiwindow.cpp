// Small accessors of srs/VIUIWindow. The classes are partial: only the members these functions touch.

class VIUIWindow {
public:
    ~VIUIWindow();
    void Free();

    char pad0[0x24 - 0x0];
    int f24;
};

void VIUIWindow::Free()
{
    f24 = 0;
}

VIUIWindow::~VIUIWindow()
{
}
