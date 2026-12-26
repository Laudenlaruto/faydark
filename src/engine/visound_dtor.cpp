// VISound destructor.

class VISound {
public:
    char pad[0xC];
    virtual void Update();
    virtual ~VISound();
};

VISound::~VISound()
{
}
