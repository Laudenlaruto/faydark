// VIWndCombo: when its list has a new selection. The classes are partial.

class VIWidget {
public:
    int Selection() const;
    void SetListSelection(int index);
};

class VIWnd {
public:
    void OnMessage(VIWnd *from, int message, int a, int b);

    char pad0[40];
};

class VIWndCombo : public VIWnd {
public:
    void OnMessage(VIWnd *from, int message, int a, int b);

    VIWidget *widget;           // 0x28
};

void VIWndCombo::OnMessage(VIWnd *from, int message, int a, int b)
{
    if (message == 295) {
        VIWndCombo *combo = (VIWndCombo *)b;
        if (combo == this) {
            VIWidget *list = combo->widget;
            list->SetListSelection(list->Selection());
        }
    } else {
        VIWnd::OnMessage(from, message, a, b);
    }
}
