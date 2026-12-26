// Actor and scene filter constructors.
class VIActorFilter {
public:
    int mask;       // 0x00
    VIActorFilter();
    virtual ~VIActorFilter();
    void Init();
};

class VISceneFilter {
public:
    int unknown0[4];
    VISceneFilter();
    virtual ~VISceneFilter();
    void Init();
};

VIActorFilter::VIActorFilter()
{
    Init();
}

VISceneFilter::VISceneFilter()
{
    Init();
}
