// VIZone: what a segment runs into. The classes are partial.
#include "vimath.h"

template <class T> class VIArray {
public:
    int size;                   // 0x00
    T *data;                    // 0x04
};

class VICollide {
public:
    int SetPreTranslations(int count, VIVect3 *translations);
};

struct VISceneIntersectVars {
    int unknown0[9];
    VICollide *collide;         // 0x24
};

class VIZone {
public:
    int QueryIntersection(VISceneIntersectVars &vars);
    int QueryIntersection(int node, VISceneIntersectVars &vars);

    int unknown0[17];
    int nodes;                  // 0x44
    int unknown48[3];
    VIArray<VIVect3> preTranslations;   // 0x54
};

int VIZone::QueryIntersection(VISceneIntersectVars &vars)
{
    VIArray<VIVect3> &moves = preTranslations;
    if (moves.size > 0 && vars.collide->SetPreTranslations(moves.size, moves.data) < 0)
        return -1;
    if (nodes) {
        if (QueryIntersection(0, vars) < 0)
            return -1;
    } else {
        if (QueryIntersection(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}
