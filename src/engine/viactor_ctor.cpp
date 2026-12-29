// VIActor: the constructor. The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

class VIActor {
public:
    VIActor();

    VIMatrix44 objectToWorld;   // 0x00
    int unknown40;
    VIVect3 position;           // 0x44
    VIVect3 rotation;           // 0x50
    float scale;                // 0x5C
    int unknown60;
    int unknown64;
    int unknown68;
    int unknown6C;
    VIQuat unknown70;
    int unknown80;
    int unknown84;
    VIQuat unknown88;
    int unknown98;
    int unknown9C;
};

VIActor::VIActor()
{
    unknown40 = 0;
    unknown60 = -1;
    unknown64 = 0;
    unknown68 = -1;
    unknown80 = 0;
    unknown84 = 0;
    unknown98 = -1;
    unknown9C = -1;
}
