// VIWndStationLogin: what its text field and the window of the error tell it. The classes are partial.
#include "viuiwindow.h"

class VIWndEdit : public VIWnd {
public:
    int unknown24[97];
    unsigned short *text;       // 0x1A8
};

class VIWndStationLogin : public VIWnd {
public:
    void OnMessage(VIWnd *from, int message, int value, int extra);

    char user[256];             // 0x024
    char password[256];         // 0x124
    VIWndEdit *edit;            // 0x224
    VIUIWindow window;          // 0x228
    int item;                   // 0x398
};

void VIWndStationLogin::OnMessage(VIWnd *from, int message, int value, int extra)
{
    switch (message) {
    case 295:
        if ((VIWnd *)extra == this && (VIWndEdit *)value != edit) {
            window.Init(mUI, VIVect2I(0, 0), VIVect2I(320, 224), 300, 7, 0);
            window.Open(false);
        }
        break;
    case 259:
        edit->Hide();
        SetFocus(this, true);
        switch (item) {
        case 0:
            VIString::str16to8(user, sizeof(user), edit->text);
            break;
        case 1:
            VIString::str16to8(password, sizeof(password), edit->text);
            break;
        }
        break;
    case 260:
        edit->Hide();
        SetFocus(this, true);
        break;
    default:
        VIWnd::OnMessage(from, message, value, extra);
        break;
    }
}
