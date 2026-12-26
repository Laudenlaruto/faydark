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

#ifdef NONMATCHING
// retail reserves a 0x30 byte frame
void VIWndLegal::OnDrawSelf()
{
    VITimer::GetTime();
    SetFocus(0, true);
}
#endif
