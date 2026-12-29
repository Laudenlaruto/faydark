// VIWndLegal::OnDrawSelf.

class VITimer {
public:
    static int GetTime();
};

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool focus);
};

class VIWndLegal : public VIWnd {
public:
    void OnDrawSelf();
};

// Retail's frame is 0x30 (0x010BF8A8) and nothing touches sp+0 to sp+31: a local that is not used. Only its size is known, not its type.
void VIWndLegal::OnDrawSelf()
{
    unsigned short text[16];
    VITimer::GetTime();
    SetFocus(0, true);
}
