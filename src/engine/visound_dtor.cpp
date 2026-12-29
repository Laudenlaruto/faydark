// VISound destructor.

class VIResource {
public:
    char pad[0xC];
};

class VISound : public VIResource {
public:
    virtual ~VISound() = 0;
    virtual float Volume() const = 0;
    virtual void SetVolume(float volume) = 0;
    virtual float Pan() const = 0;
    virtual void SetPan(float pan) = 0;
    virtual int IsCached() = 0;
};

VISound::~VISound()
{
}
