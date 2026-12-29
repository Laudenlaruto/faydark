// VIZone: the constructor. The classes are partial; the elements of the arrays stand here only for their names.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

struct VIZoneRoom { int unknown; };
struct VIResourceElem { int unknown; };
struct VIZoneStaticTableElem { int unknown; };
struct VIRadialFloraModel { int unknown; };
struct VIRadialFloraDist { int unknown; };
struct VIRadialFloraSet { int unknown; };

class VIZoneTree {
public:
    VIZoneTree();

    int unknown0[4];
};

class VIZone {
public:
    VIZone();
    int Clear();

    static VIMatrix44 IdentityMatrix;

    int unknown0[8];
    VIVect3 unknown20;
    VIBBox box;                                 // 0x2C
    VIZoneTree tree;                            // 0x44
    VIArray<VIVect3> points;                    // 0x54
    VIArray<VIZoneRoom> rooms;                  // 0x5C
    VIArray<VIResourceElem> resources;          // 0x64
    VIArray<VIZoneStaticTableElem> statics;     // 0x6C
    VIArray<VIRadialFloraModel> floraModels;    // 0x74
    VIArray<VIRadialFloraDist> floraDists;      // 0x7C
    VIArray<VIRadialFloraSet> floraSets;        // 0x84
    VIMatrix44 unknown90 __attribute__((aligned(16)));
    VIVect3 unknownD0[32];
};

VIZone::VIZone()
{
    IdentityMatrix.Identity();
    Clear();
}
