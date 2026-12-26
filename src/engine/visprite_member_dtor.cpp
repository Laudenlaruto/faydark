// Destructors of the sprite classes holding a member object.

class VIParticleEmitter {
public:
    ~VIParticleEmitter();

    char pad[4];
};

class VIEffectVolume {
public:
    ~VIEffectVolume();

    char pad[4];
};

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VISprite : public VISpriteLayout {
public:
    virtual void Dummy();
    virtual ~VISprite();
};

class VIParticleSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VIParticleSprite();

    char pad40[0x10];
    VIParticleEmitter mEmitter;
};

class VIEffectVolumeSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VIEffectVolumeSprite();

    char pad40[0x18];
    VIEffectVolume mVolume;
};

VIParticleSprite::~VIParticleSprite()
{
}

VIEffectVolumeSprite::~VIEffectVolumeSprite()
{
}
