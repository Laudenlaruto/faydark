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

#ifdef NONMATCHING
// retail leaves v0 unset when not the McErr window; also needs -G0.
int VIWnd::OnDrawSelf()
{
    if (this == &sWndMcErr)
        return sWndMcErr.OnDrawSelf();
    return 0;
}
#endif
