// VIRasterTess: cuts polygons along planes, so that near ones are drawn right. The class is partial.
#ifndef VIRASTERTESS_H
#define VIRASTERTESS_H

#include "vimath.h"
#include "vicolor.h"

struct VITessVertex {
    VIVect3 position;           // 0x00
    VIVect3 normal;             // 0x0C
    VIColor32F color;           // 0x18
    VIVect2 uv;                 // 0x28

    void Interpolate(const VITessVertex &from, const VITessVertex &to, float t);
};

class VIRasterTess {
public:
    int Tessellate(int count, VITessVertex *vertices);
    int Split(int count, VITessVertex *in, VIPlane &plane, int &frontCount, VITessVertex *front, int &backCount, VITessVertex *back);
};

#endif
