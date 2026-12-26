// srs/VIParticleEmitter.

#include "vimath.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 &out, const VIMatrix44 &in);

class VILLink {
public:
    char unknown0[0x10];
    int linked;
};

class VILList {
public:
    VILLink *RemHead();
};

class VIParticleEmitter {
public:
    void SetAttractor(const VIVect3 &position, float strength);
    void UnlinkAllMotifBlenders();
    char unknown0[0xB0];
    VILList blenders;
    char unknownB1[0x3C4 - 0xB1];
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
    VILLink *link;
    while ((link = blenders.RemHead()) != 0)
        link->linked = 0;
}
