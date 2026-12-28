// Small accessors of srs/VIGUIDataModel. The classes are partial: only the members these functions touch.
enum ModelType { ModelType_0 };

extern "C" char *strncpy(char *, const char *, unsigned int);

extern "C" void *memset(void *, int, unsigned int);

class VIGUIDataModel {
public:
    void Initialize();
    void *GetName();
    void SetModelType(ModelType a0);
    ModelType GetModelType();
    void SetName(const char *a0);

    char name[0x20];
    ModelType f20;
};

void *VIGUIDataModel::GetName()
{
    return this;
}

ModelType VIGUIDataModel::GetModelType()
{
    return f20;
}

void VIGUIDataModel::SetName(const char *a0)
{
    strncpy(name, a0, 0x1F);
}

void VIGUIDataModel::Initialize()
{
    memset(this, 0, 0x20);
    SetModelType(ModelType_0);
}

void VIGUIDataModel::SetModelType(ModelType a0)
{
    f20 = a0;
}
