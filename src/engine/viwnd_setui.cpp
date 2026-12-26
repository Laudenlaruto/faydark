// VIWnd UI selection.
class VIUI;
class VIWnd {
public:
    static VIUI *mUI;
    static VIWnd *mFocus;
};

#ifdef NONMATCHING
// needs -G0 (gp-relative statics), and one store order.
void VISetWindowUI(VIUI *ui)
{
    VIWnd::mUI = ui;
    VIWnd::mFocus = 0;
}
#endif
