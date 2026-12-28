// VIRadialFloraSystem: the constructor, and CalcZoneIndex. The classes are partial.
#include "vimath.h"

class VIWorld {
public:
    int FindLeaf(const VIVect3 &location, int &zone, int &leaf) const;
};

class VIScene {
public:
    int GetWorldGridCenter(int x, int z, VIVect3 &center) const;

    int f0;
    VIWorld world;              // 0x04
};

class VIRadialFloraSystem {
public:
    struct VIRadialFloraLoc {
        int zone;               // 0x00
        int x;                  // 0x04
        int z;                  // 0x08
    };

    VIRadialFloraSystem();
    int CalcZoneIndex(VIRadialFloraLoc &location);

    VIScene *scene;             // 0x00
    int f4;
    int f8;
    int fC;
    VIVect2I corner;            // 0x10
    VIVect2I size;              // 0x18
    int f20[9];                 // 0x20
};

VIRadialFloraSystem::VIRadialFloraSystem()
{
    scene = 0;
    fC = -1;
    f4 = 0;
    f8 = 0;
    for (int i = 0; i < 9; i++)
        f20[i] = 0;
}

int VIRadialFloraSystem::CalcZoneIndex(VIRadialFloraLoc &location)
{
    int leaf;
    VIVect3 center;
    scene->GetWorldGridCenter(location.x, location.z, center);
    scene->world.FindLeaf(center, location.zone, leaf);
    return 0;
}
