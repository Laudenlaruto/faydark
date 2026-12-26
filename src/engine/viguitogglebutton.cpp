// Small accessors of srs/VIGUIToggleButton. The classes are partial: only the members these functions touch.
enum VIUITexId { VIUITexId_0 };

class VIGUIToggleDataModel {
public:
    void Toggle();
};

class VIGUIToggleButton {
public:
    int OnKeyDown(int a0);
    int GetToggleDataModel();
    void SetToggleTexture(VIUITexId a0);

    char pad0[0x28 - 0x0];
    int f28;
    char pad2C[0x98 - 0x2C];
    VIUITexId f98;
};

int VIGUIToggleButton::GetToggleDataModel()
{
    return f28;
}

void VIGUIToggleButton::SetToggleTexture(VIUITexId a0)
{
    f98 = a0;
}

int VIGUIToggleButton::OnKeyDown(int a0)
{
    if (!f28)
        return 0;
    if (a0 == 0xD || a0 == 0x86)
        ((VIGUIToggleDataModel *)f28)->Toggle();
    return 0;
}
