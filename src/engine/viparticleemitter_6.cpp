// srs/VIParticleEmitter.

#include "vimath.h"
#include "vilist.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 &out, const VIMatrix44 &in);

class VIMotifBlender : public VILNode {
public:
    int linked;                 // 0x10
};

class VIParticleEmitter {
public:
    void SetAttractor(const VIVect3 &position, float strength);
    void UnlinkAllMotifBlenders();
    char unknown0[0xB0];
    VILList blenders;           // 0xB0
    char unknownBC[0x3C4 - 0xBC];
    VIVect3 attractor;
    float attractorStrength;
    int unknown3D4;
    int hasAttractor;
};

void VIParticleEmitter::SetAttractor(const VIVect3 &position, float strength)
{
    attractor = position;
    hasAttractor = 1;
    attractorStrength = strength;
}

void VIParticleEmitter::UnlinkAllMotifBlenders()
{
    VIMotifBlender *link;
    while ((link = (VIMotifBlender *)blenders.RemHead()) != 0)
        link->linked = 0;
}
