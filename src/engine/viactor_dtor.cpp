// VIActor destructor.

class VIMatrix44 {
public:
    ~VIMatrix44();
};

class VIActor {
public:
    ~VIActor();

    VIMatrix44 mMember;
};

VIActor::~VIActor()
{
}
