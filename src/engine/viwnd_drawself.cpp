// VIWnd default self draw: the memory card error window draws its own.
class VIWndMcErr;
class VIWnd {
public:
    int OnDrawSelf();
};
class VIWndMcErr : public VIWnd {
public:
    int OnDrawSelf();
};
extern VIWndMcErr sWndMcErr;

int VIWnd::OnDrawSelf()
{
    if (this == &sWndMcErr)
        return sWndMcErr.OnDrawSelf();
}
