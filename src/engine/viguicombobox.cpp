// Small accessors of srs/VIGUIComboBox. The classes are partial: only the members these functions touch.

class VIGUIComboBox {
public:
    int OnKeyUp(int a0);
    void SetPopupSize(int a0, int a1);

    char pad0[0x11C - 0x0];
    int f11C;
    int f120;
};

int VIGUIComboBox::OnKeyUp(int a0)
{
    return 0;
}

void VIGUIComboBox::SetPopupSize(int a0, int a1)
{
    f11C = a0;
    f120 = a1;
}
