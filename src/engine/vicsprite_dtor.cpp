// VICSprite destructor.

class VICSpritePartEmitter;

template <class T>
class VIArray {
public:
    ~VIArray();

    char pad[8];
};

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VIHSprite : public VISpriteLayout {
public:
    virtual void Dummy();
    virtual ~VIHSprite();
};

class VICSprite : public VIHSprite {
public:
    virtual void Dummy();
    virtual ~VICSprite();
    void Clear();

    char pad40[0x11C8];
    VIArray<VICSpritePartEmitter> mEmitters;
};

VICSprite::~VICSprite()
{
    Clear();
}
