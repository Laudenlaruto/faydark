// VIParticleSprite constructor.

class VISprite {
public:
    VISprite();

    char pad0[0x34];
    int mType;
    int pad38;
    virtual void Update();
};

class VIParticleEmitter {
public:
    VIParticleEmitter();

    char pad[0x3E0];
};

class VIParticleSprite : public VISprite {
public:
    VIParticleSprite();
    virtual void Update();

    int f40;
    char pad44[0x50 - 0x44];
    VIParticleEmitter mEmitter;
    int f430;
};

VIParticleSprite::VIParticleSprite()
{
    mType = 0xA;
    f40 = -1;
    f430 = 0;
}
