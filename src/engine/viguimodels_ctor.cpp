// GUI data model constructors.

enum ModelType { TYPE_NONE, TYPE_STRING, TYPE_TOGGLE };

class VIGUIDataModel {
public:
    VIGUIDataModel(ModelType type);
    VIGUIDataModel(const char *name, ModelType type);

    char pad[0x24];
    virtual void Update();
};

class VIGUIStringDataModel : public VIGUIDataModel {
public:
    VIGUIStringDataModel();
    VIGUIStringDataModel(const char *name);
    void InitializeString();
    virtual void Update();
};

class VIGUIToggleDataModel : public VIGUIDataModel {
public:
    VIGUIToggleDataModel();
    VIGUIToggleDataModel(const char *name);
    void InitializeToggle();
    virtual void Update();
};

VIGUIStringDataModel::VIGUIStringDataModel()
    : VIGUIDataModel(TYPE_STRING)
{
    InitializeString();
}

VIGUIStringDataModel::VIGUIStringDataModel(const char *name)
    : VIGUIDataModel(name, TYPE_STRING)
{
    InitializeString();
}

VIGUIToggleDataModel::VIGUIToggleDataModel()
    : VIGUIDataModel(TYPE_TOGGLE)
{
    InitializeToggle();
}

VIGUIToggleDataModel::VIGUIToggleDataModel(const char *name)
    : VIGUIDataModel(name, TYPE_TOGGLE)
{
    InitializeToggle();
}
