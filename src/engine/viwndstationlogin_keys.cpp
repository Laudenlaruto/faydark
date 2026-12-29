// VIWndStationLogin: the keys of the dialog. The classes are partial.

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool focus);

    int unknown0[7];
    int f1C;                    // 0x1C
    int unknown20;
};

class VIWndEdit : public VIWnd {
public:
    void SetText(const char *text);
};

class VIWndStationLogin : public VIWnd {
public:
    void OnKeyDown(int key);

    char user[256];             // 0x024
    char password[256];         // 0x124
    VIWndEdit *edit;            // 0x224
    char pad228[920 - 552];
    int item;                   // 0x398
};

void VIWndStationLogin::OnKeyDown(int key)
{
    switch (key) {
    case 138:
        item = (item + 2) % 3;
        break;
    case 139:
        item = (item + 1) % 3;
        break;
    case 134:
        switch (item) {
        case 0:
        case 1:
            edit->f1C = 1;
            SetFocus(edit, true);
            switch (item) {
            case 0:
                edit->SetText(user);
                return;
            case 1:
                edit->SetText(password);
                return;
            }
            break;
        case 2:
            SetFocus(0, true);
            break;
        }
        break;
    }
}
