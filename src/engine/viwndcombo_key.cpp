// VIWndCombo: the keys of its open list. The classes are partial.

class VIWidget {
public:
    void SetSelection(int index);
    int ListSelection() const;
    void SetListSelection(int index);
};

class VIWnd;

class VIWndHead {
public:
    int f0[5];
    VIWnd *parent;              // 0x14
    int f18[2];
    virtual void v1();          // vtable at 0x20
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void OnMessage(VIWnd *from, int message, int a, int b);
};

class VIWnd : public VIWndHead {
public:
    int f24;
};

class VIWndCombo : public VIWnd {
public:
    virtual void OnKeyDown(int key);

    VIWidget *widget;           // 0x28
};

void VIWndCombo::OnKeyDown(int key)
{
    switch (key) {
    case 138:
        widget->SetListSelection(widget->ListSelection() - 1);
        break;
    case 139:
        widget->SetListSelection(widget->ListSelection() + 1);
        break;
    case 132:
        parent->OnMessage(this, 308, 0, 0);
        break;
    case 134:
        widget->SetSelection(widget->ListSelection());
        parent->OnMessage(this, 308, 0, 0);
        break;
    }
}
