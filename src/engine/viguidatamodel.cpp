// Small accessors of srs/VIGUIDataModel. The classes are partial: only the members these functions touch.
enum ModelType { ModelType_0 };

class VIGUIDataModel {
public:
    void *GetName();
    void SetModelType(ModelType a0);
    ModelType GetModelType();

    char pad0[0x20 - 0x0];
    ModelType f20;
};

void *VIGUIDataModel::GetName()
{
    return this;
}

void VIGUIDataModel::SetModelType(ModelType a0)
{
    f20 = a0;
}

ModelType VIGUIDataModel::GetModelType()
{
    return f20;
}
