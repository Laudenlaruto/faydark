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

// Matched by the permuter farm (4 changed lines from the draft).
int VIWnd::OnDrawSelf() {
    if (this == (& sWndMcErr)) {
        return sWndMcErr . OnDrawSelf();
        return 0;
    }
}
