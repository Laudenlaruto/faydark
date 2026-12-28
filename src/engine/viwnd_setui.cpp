// VIWnd UI selection.
class VIUI;
class VIWnd {
public:
    static VIUI *mUI;
    static VIWnd *mFocus;
};

void VISetWindowUI(VIUI *ui)
{
    VIWnd::mFocus = 0;
    VIWnd::mUI = ui;
}
