// Small accessors of srs/VIEffectVolume. The classes are partial: only the members these functions touch.

#include "vimath.h"

extern "C" void free(void *);
class VIScene;

class VIEffectVolume {
public:
    ~VIEffectVolume();
    int Type() const;
    float Density() const;
    int Flags() const;
    static VIScene *mScene[];  // unsized: not addressed through gp in retail
    static void GlobalFree();
    void Free();
    void SetDensity(float density);
    void SetFlags(unsigned int flags);
    void OnResize(const VIBBox &box);
    int Surface(int i) const;
    void DetachSurface(int i);
    void DetachAllResources();
    void FreeParticles();

    char pad0[0x8];
    VIVect3 min;                // 0x08
    VIVect3 max;                // 0x14
    int resized;                // 0x20
    int f24;
    char pad28[0x2C - 0x28];
    float f2C;
    char pad30[0x3C - 0x30];
    int f3C;
    int surfaces[2];            // 0x40
    int dirty;                  // 0x48
    char pad4C[0x58 - 0x4C];
    void *particles;            // 0x58
};

// The cards that fall, drift and blow about.
VIVect3 sFallEffect[2][30][4];
VIVect3 sFogCard[8][4];
VIVect3 sDustCard[60][4];

int VIEffectVolume::Type() const
{
    return f24;
}

float VIEffectVolume::Density() const
{
    return f2C;
}

int VIEffectVolume::Flags() const
{
    return f3C;
}

VIEffectVolume::~VIEffectVolume()
{
}

void VIEffectVolume::GlobalFree()
{
    mScene[0] = 0;
}

void VIEffectVolume::Free()
{
    DetachAllResources();
    FreeParticles();
}

void VIEffectVolume::SetDensity(float density)
{
    f2C = density;
    dirty = 1;
}

void VIEffectVolume::SetFlags(unsigned int flags)
{
    f3C = flags;
}

void VIEffectVolume::OnResize(const VIBBox &box)
{
    min = box.min;
    max = box.max;
    resized = 1;
    dirty = 1;
}

int VIEffectVolume::Surface(int i) const
{
    return surfaces[i];
}

void VIEffectVolume::DetachAllResources()
{
    DetachSurface(0);
    DetachSurface(1);
}

void VIEffectVolume::FreeParticles()
{
    if (particles)
        free(particles);
    particles = 0;
}
