// VIPointLight constructor.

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

    char pad0[0x34];
    int mType;
    int pad38;
    virtual void Update();
};

class VIPointLight : public VISprite {
public:
    VIPointLight();
    virtual void Update();

    VIQuad mPosition;
};

VIPointLight::VIPointLight()
{
    mType = 8;
    mPosition.Clear();
}
