// VIGUIDataModel(ModelType) constructor.
enum ModelType { MODEL_TYPE_0 };
class VIGUIDataModel {
public:
    char pad0[0x24];
    VIGUIDataModel(ModelType t);
    virtual ~VIGUIDataModel();
    void SetModelType(ModelType t);
};

VIGUIDataModel::VIGUIDataModel(ModelType t)
{
    SetModelType(t);
}
