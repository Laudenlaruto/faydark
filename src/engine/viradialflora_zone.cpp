// VIRadialFloraSystem: in which zone a place of its grid lies. The classes are partial.
#include "vimath.h"

class VIWorld {
public:
    int FindLeaf(const VIVect3 &at, int &zone, int &leaf) const;

    int unknown;
};

class VIScene {
public:
    int GetWorldGridCenter(int column, int row, VIVect3 &center) const;

    int unknown0;
    VIWorld world;              // 0x04
};

struct VIRadialFloraLoc {
    int zone;                   // 0x00
    int row;                    // 0x04
    int column;                 // 0x08
};

class VIRadialFloraSystem {
public:
    int CalcZoneIndex(VIRadialFloraLoc &at);

    VIScene *scene;             // 0x00
};

int VIRadialFloraSystem::CalcZoneIndex(VIRadialFloraLoc &at)
{
    int leaf;
    VIVect3 center;
    scene->GetWorldGridCenter(at.column, at.row, center);
    scene->world.FindLeaf(center, at.zone, leaf);
    return 0;
}
