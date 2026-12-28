// VIGUIPage input forwarding to the focused widget.

class VIWnd;

class VIWidgetLayout {
public:
    char pad0[0x94];
};

class VIWidget : public VIWidgetLayout {
public:
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual int OnKeyUp(int key);
    virtual void Dummy9();
    virtual int OnMessage(VIWnd *sender, int a, int b, int c);
};

struct VIGUIGrid {
    int width;
    int height;
    int column;
    int row;
    VIWidget ***cells;

    VIWidget *Focus()
    {
        if (!cells)
            return 0;
        return cells[column][row];
    }
};

class VIGUIPage {
public:
    void OnKeyUp(int key);
    void OnMessage(VIWnd *sender, int a, int b, int c);

    char pad0[0x4C];
    VIGUIGrid mGrid;
};

void VIGUIPage::OnKeyUp(int key)
{
    VIWidget *widget = mGrid.Focus();

    if (widget) {
        widget->OnKeyUp(key);
    }
}

void VIGUIPage::OnMessage(VIWnd *sender, int a, int b, int c)
{
    VIWidget *widget = mGrid.Focus();

    if (widget) {
        widget->OnMessage(sender, a, b, c);
    }
}
