// srs/VIWndDnas.

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool focus);
};

class VIWndDnas : public VIWnd {
public:
    void OnKeyDown(int key);
};

void VIWndDnas::OnKeyDown(int key)
{
    if (key == 0xD || key == 0x86)
        SetFocus(0, true);
}
