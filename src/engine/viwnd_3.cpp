// srs/VIWnd_3.

class VIUI;

class VIWnd {
public:
    static VIUI *UI();

    static VIUI *mUI;
};

VIUI *VIWnd::UI()
{
    return mUI;
}
