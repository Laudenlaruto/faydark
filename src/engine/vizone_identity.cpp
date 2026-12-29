// VIZone: the matrix of what stands where it is. Its constructor runs before main().
#define VIMATRIX44_CTOR
#include "vimath.h"

class VIZone {
public:
    static VIMatrix44 IdentityMatrix;
};

VIMatrix44 VIZone::IdentityMatrix;
