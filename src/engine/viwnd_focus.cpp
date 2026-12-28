// VIWnd: drawing itself and its children, and the focus. The classes are partial.

extern "C" int scePrintf(const char *format, ...);

template <class T> class VISet {
public:
    struct Node {
        int parent, left, right, color;
        T item;                 // 0x10
    };

    T &operator[](int i) { return nodes[i].item; }
    int Begin() const;
    int End() const;
    int Next(int i) const;

    int f0, f4;
    Node *nodes;                // 0x08
    int fC, f10;
};

class VIWnd {
public:
    VISet<VIWnd *> children;    // 0x00
    VIWnd *parent;              // 0x14
    int f18;
    int visible;                // 0x1C
    virtual ~VIWnd();           // vtable at 0x20
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void v4();
    virtual void v5();
    virtual void OnMessage(VIWnd *wnd, int message, int a, int b);

    void SetFocus(VIWnd *wnd, bool now);

    static VIWnd *mFocus;
};

class VIWndMcErr : public VIWnd {
public:
    virtual void OnDrawSelf();
    virtual void OnMessage(VIWnd *wnd, int message, int a, int b);
};

extern VIWndMcErr sWndMcErr;
extern int mcErrOn;

void VIWnd::OnDraw()
{
    if (this == &sWndMcErr)
        ((VIWndMcErr *)this)->VIWndMcErr::OnDrawSelf();
    else
        OnDrawSelf();
    for (int i = children.Begin(); i != children.End(); i = children.Next(i)) {
        VIWnd *child = children[i];
        if (child->visible)
            child->OnDraw();
    }
}

void VIWnd::SetFocus(VIWnd *wnd, bool now)
{
    scePrintf("VIWnd :: SetFocus (this = %d, Window = %d, mFocus = %d)\n", this, wnd, mFocus);
    if (now) {
        if (mFocus) {
            scePrintf("Calling OnMessage for mFocus = %d, Window = %d\n", mFocus, wnd);
            mFocus->OnMessage(mFocus, 295, (int)mFocus, (int)wnd);
        }
        if (wnd) {
            scePrintf("Calling OnMessage for Window = %d\n", wnd);
            if (!mcErrOn) {
                wnd->OnMessage(mFocus, 295, (int)mFocus, (int)wnd);
            } else {
                scePrintf("\tWindow = %d, sWndMcErr = %d\n", wnd, &sWndMcErr);
                sWndMcErr.VIWndMcErr::OnMessage(mFocus, 295, (int)mFocus, (int)wnd);
                wnd = &sWndMcErr;
            }
        }
    }
    mFocus = wnd;
}
