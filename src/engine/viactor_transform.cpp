// Small members of srs/VIActor. The classes are partial: only the members these functions touch.

#include "vimath.h"

class VIActor {
public:
    void CalcObjectToWorld();

    char objectToWorld[0x44];   // 0x00: VIMatrix44
    VIVect3 position;           // 0x44
    VIVect3 rotation;           // 0x50
    float scale;                // 0x5C
};

void VIActor::CalcObjectToWorld()
{
    ((VIMatrix44 *)objectToWorld)->Transform(rotation, scale, position);
}
