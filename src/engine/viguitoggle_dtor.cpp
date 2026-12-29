// VIGUIToggleDataModel destructor.

class VIGUIDataModel {
public:
    char pad[0x24];
    virtual ~VIGUIDataModel() {}
};

class VIGUIToggleDataModel : public VIGUIDataModel {
public:
    virtual ~VIGUIToggleDataModel();
};

VIGUIToggleDataModel::~VIGUIToggleDataModel()
{
}
