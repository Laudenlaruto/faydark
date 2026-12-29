// VISprite destructor.

class VIResource {
public:
    char pad[0xC];
};

class VISprite : public VIResource {
public:
    char padC[0x3C - 0xC];
    virtual ~VISprite();
};

VISprite::~VISprite()
{
}
