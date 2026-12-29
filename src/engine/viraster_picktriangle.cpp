// VIRaster: whether a line to pick things with hits a triangle. The classes are partial.
#define VIPLANE_CTOR
#define VIVECT3_CROSS
#include "vimath.h"

class VIPickSegment {
public:
    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    VIVect3 delta;              // 0x18
    VIVect3 direction;          // 0x24
    float length;               // 0x30
    float inverseLength;        // 0x34
    float hit;                  // 0x38: how far along, 0 to 1
    int hitMaterial;            // 0x3C
    VIVect3 hitNormal;          // 0x40
};

class VIRaster {
public:
    int Pick(VIPickSegment &segment, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int PointInTriangle(VIVect3 &point, VIPlane &plane, VIVect3 &a, VIVect3 &b, VIVect3 &c);
};

int VIRaster::Pick(VIPickSegment &segment, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c)
{
    int result = 0;
    VIPlane plane;
    VIVect3 point;
    if (plane(a, b, c)) {
        float from = segment.start.Dot(plane.n) + plane.d;
        if (from > 0.0f) {
            float to = segment.end.Dot(plane.n) + plane.d;
            if (to < 0.0f) {
                float hit = from / (from - to);
                if (hit < segment.hit) {
                    point = segment.delta;
                    point *= hit;
                    point += segment.start;
                    if (PointInTriangle(point, plane, a, b, c)) {
                        segment.hitMaterial = material;
                        segment.hit = hit;
                        segment.hitNormal = plane.n;
                        result = 1;
                    }
                }
            }
        }
    }
    return result;
}

int VIRaster::PointInTriangle(VIVect3 &point, VIPlane &plane, VIVect3 &a, VIVect3 &b, VIVect3 &c)
{
    VIVect3 edge;
    VIVect3 way;
    VIVect3 cross;
    edge.Set(b.x - a.x, b.y - a.y, b.z - a.z);
    way = point;
    way -= b;
    cross.Cross(edge, way);
    if (cross.Dot(plane.n) > 0.0f)
        return 0;
    edge.Set(c.x - b.x, c.y - b.y, c.z - b.z);
    way = point;
    way -= c;
    cross.Cross(edge, way);
    if (cross.Dot(plane.n) > 0.0f)
        return 0;
    edge.Set(a.x - c.x, a.y - c.y, a.z - c.z);
    way = point;
    way -= a;
    cross.Cross(edge, way);
    if (cross.Dot(plane.n) > 0.0f)
        return 0;
    return 1;
}
