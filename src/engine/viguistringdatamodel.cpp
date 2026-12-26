// Small accessors of srs/VIGUIStringDataModel. The classes are partial: only the members these functions touch.

class VIGUIStringDataModel {
public:
    int GetString();
    void SetMaxLength(int a0);
    int GetMaxLength();
    void InitializeString();

    char pad0[0x28 - 0x0];
    int f28;
    int f2C;
};

int VIGUIStringDataModel::GetString()
{
    return f28;
}

void VIGUIStringDataModel::SetMaxLength(int a0)
{
    f2C = a0;
}

int VIGUIStringDataModel::GetMaxLength()
{
    return f2C;
}

void VIGUIStringDataModel::InitializeString()
{
    f2C = -1;
    f28 = 0;
}
