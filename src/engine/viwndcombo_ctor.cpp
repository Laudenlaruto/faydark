// Constructors of windows that only install their vtable.

class VIWnd {
public:
    VIWnd();

    char pad[0x20];
    virtual void OnDrawSelf();
};

class VIWndCombo : public VIWnd {
public:
    VIWndCombo();
    virtual void OnDrawSelf();
};

VIWndCombo::VIWndCombo()
{
}

class VIWndLegal : public VIWnd {
public:
    VIWndLegal();
    virtual void OnDrawSelf();
};

VIWndLegal::VIWndLegal()
{
}

class VIWindowManager : public VIWnd {
public:
    VIWindowManager();
    virtual void OnDrawSelf();
};

VIWindowManager::VIWindowManager()
{
}
