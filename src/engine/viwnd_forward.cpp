// VIWnd input forwarding to the parent window.

class VIWndLayout {
public:
    char pad0[0x14];
    class VIWnd *mParent;
    char pad18[0x20 - 0x18];
};

class VIWndMcErr;

class VIWnd : public VIWndLayout {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int a, int b, int c);
};

class VIWndMcErr {
public:
    void OnKeyDown(int key);
    void OnKeyUp(int key);
    void OnMessage(VIWnd *from, int a, int b, int c);
};

extern VIWndMcErr sWndMcErr[];

void VIWnd::OnKeyDown(int key)
{
    if (this == (VIWnd *)sWndMcErr) {
        sWndMcErr->OnKeyDown(key);
        return;
    }
    if (mParent)
        mParent->OnKeyDown(key);
}

void VIWnd::OnKeyUp(int key)
{
    if (this == (VIWnd *)sWndMcErr) {
        sWndMcErr->OnKeyUp(key);
        return;
    }
    if (mParent)
        mParent->OnKeyUp(key);
}

void VIWnd::OnMessage(VIWnd *from, int a, int b, int c)
{
    if (this == (VIWnd *)sWndMcErr) {
        sWndMcErr->OnMessage(from, a, b, c);
        return;
    }
    if (mParent)
        mParent->OnMessage(from, a, b, c);
}
