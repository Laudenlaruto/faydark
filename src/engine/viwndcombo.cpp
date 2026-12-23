// Small accessors of srs/VIWndCombo. The classes are partial: only the members these functions touch.

class VIWndCombo {
public:
    void Free();
    void OnKeyUp(int a0);
    int Widget();
    void OnSelect();

    char pad0[0x28 - 0x0];
    int f28;
};

void VIWndCombo::Free()
{
}

void VIWndCombo::OnKeyUp(int a0)
{
}

int VIWndCombo::Widget()
{
    return f28;
}

void VIWndCombo::OnSelect()
{
}
