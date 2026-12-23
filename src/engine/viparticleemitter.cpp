// Small accessors of srs/VIParticleEmitter. The classes are partial: only the members these functions touch.

class VIMotifBlender {
public:
    float Factor() const;
    int Motif();

    char pad0[0x10 - 0x0];
    int f10;
    float f14;
};

class VIParticleDefinition {
public:
    int Texture() const;
    void SetTextureConfiguration(int a0);

    char pad0[0x2F8 - 0x0];
    int f2F8;
    char pad2FC[0x30C - 0x2FC];
    int f30C;
};

class VIParticleEmitter {
public:
    const char *Space() const;
    const char *Location() const;
    const char *LastLocation() const;
    const char *Direction() const;
    int ParticleCount() const;
    void ClearAttractor();

    char pad0[0x10 - 0x0];
    char f10;
    char pad11[0x1C - 0x11];
    char f1C;
    char pad1D[0x28 - 0x1D];
    char f28;
    char pad29[0x60 - 0x29];
    char f60;
    char pad61[0xAC - 0x61];
    int fAC;
    char padB0[0x3D8 - 0xB0];
    int f3D8;
};

class VIParticleSystem {
public:
    long long Time() const;
    float DeltaTime() const;

    char pad0[0x8 - 0x0];
    long long f8;
    float f10;
};

float VIMotifBlender::Factor() const
{
    return f14;
}

int VIMotifBlender::Motif()
{
    return f10;
}

int VIParticleDefinition::Texture() const
{
    return f30C;
}

void VIParticleDefinition::SetTextureConfiguration(int a0)
{
    f2F8 = a0;
}

const char *VIParticleEmitter::Space() const
{
    return &f60;
}

const char *VIParticleEmitter::Location() const
{
    return &f10;
}

const char *VIParticleEmitter::LastLocation() const
{
    return &f1C;
}

const char *VIParticleEmitter::Direction() const
{
    return &f28;
}

int VIParticleEmitter::ParticleCount() const
{
    return fAC;
}

void VIParticleEmitter::ClearAttractor()
{
    f3D8 = 0;
}

long long VIParticleSystem::Time() const
{
    return f8;
}

float VIParticleSystem::DeltaTime() const
{
    return f10;
}
