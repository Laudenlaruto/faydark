// VINameSprite constructor.

struct VIQuad {
    float x;
    float y;
    float z;
    float w;
    void Clear() { x = 0.0f; y = 0.0f; z = 0.0f; w = 0.0f; }
};

class VISprite {
public:
    VISprite();

    char pad0[0x3C];
    virtual void Update();
};

class VINameSprite : public VISprite {
public:
    VINameSprite();
    virtual void Update();
    int Clear();

    char pad40[0x64 - 0x40];
    VIQuad mPosition;
};

#ifdef NONMATCHING
// retail calls Clear without a tail call
VINameSprite::VINameSprite()
{
    mPosition.Clear();
    Clear();
}
#endif
