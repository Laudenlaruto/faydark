// VISprite destructor.

class VISprite {
public:
    char pad[0x3C];
    virtual void Update();
    virtual ~VISprite();
};

VISprite::~VISprite()
{
}
