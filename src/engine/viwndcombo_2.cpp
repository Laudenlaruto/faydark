// srs/VIWndCombo.

class VIWidget {
public:
    int Selection() const;
    void SetListSelection(int selection);
};

class VIWndCombo {
public:
    int Init(VIWidget *widget);
    char unknown0[0x24];
    int selection;
    VIWidget *widget;
};

int VIWndCombo::Init(VIWidget *source)
{
    widget = source;
    selection = source->Selection();
    widget->SetListSelection(widget->Selection());
    return 0;
}
