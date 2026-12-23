// Small accessors of srs/VIGUIToggleDataModel. The classes are partial: only the members these functions touch.

class VIGUIToggleDataModel {
public:
    void InitializeToggle();
    int GetToggleState();

    char pad0[0x28 - 0x0];
    int f28;
};

void VIGUIToggleDataModel::InitializeToggle()
{
    f28 = 0;
}

int VIGUIToggleDataModel::GetToggleState()
{
    return f28;
}
