// VIGUIToggleDataModel destructor.

class VIGUIDataModel {
public:
    char pad[0x24];
    virtual void Update();
    virtual ~VIGUIDataModel() {}
};

class VIGUIToggleDataModel : public VIGUIDataModel {
public:
    virtual void Update();
    virtual ~VIGUIToggleDataModel();
};

VIGUIToggleDataModel::~VIGUIToggleDataModel()
{
}
