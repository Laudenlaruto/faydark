// Small accessors of srs/VIParticleSprite_2. The classes are partial: only the members these functions touch.

class VIParticleSprite {
public:
    int ParticleDefinition();
    char *ParticleEmitter();

    char pad0[0x50 - 0x0];
    char f50;
    char pad51[0xA4 - 0x51];
    int fA4;
};

int VIParticleSprite::ParticleDefinition()
{
    return fA4;
}

char *VIParticleSprite::ParticleEmitter()
{
    return &f50;
}
