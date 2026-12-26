// VIGUIDataModel destructor.

class VIGUIDataModel {
public:
    char pad[0x24];
    virtual void Update();
    virtual ~VIGUIDataModel();
};

VIGUIDataModel::~VIGUIDataModel()
{
}
