// srs/VIParticleEmitter: emitter location. A partial class.
#include "vimath.h"

class VIParticleEmitter {
public:
    void SetLocation(const VIVect3 &v);

    char pad0[0x10];
    VIVect3 position;               // 0x10
    VIVect3 lastPosition;           // 0x1C
    char pad28[0x3D4 - 0x28];
    int placed;                     // 0x3D4
};

void VIParticleEmitter::SetLocation(const VIVect3 &v)
{
    lastPosition = position;
    position = v;
    if (!placed) {
        placed = 1;
        lastPosition = position;
    }
}
