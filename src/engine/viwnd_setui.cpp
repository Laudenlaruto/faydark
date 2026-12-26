// VIWnd UI selection.
class VIUI;
class VIWnd {
public:
    static VIUI *mUI;
    static VIWnd *mFocus;
};

void VISetWindowUI(VIUI *ui)
{
    VIWnd::mUI = ui;
    VIWnd::mFocus = 0;
}
