// VICollide: the constructor. The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

class VICollBuffer;

class VICollide {
public:
    VICollide();

    int unknown0[4];
    VIMatrix44 world;                   // 0x010
    VIMatrix44 worldInverse;            // 0x050
    VIVect3 preTranslations[32];        // 0x090
    VIPool<VICollBuffer *> buffers;     // 0x210
};

VICollide::VICollide()
{
}
