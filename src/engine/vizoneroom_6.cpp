// srs/VIZoneRoom: vertex submission. A partial class.
#include "vimath.h"

struct VIZoneRoomSurface {
    int unknown0[5];
    int numVertices;                // 0x14
    int unknown18[2];
};

class VIZoneRoom {
public:
    int Vertex(VIVect3 &v);

    char pad0[0x4C];
    int current;                    // 0x4C
    int unknown50;
    int numVertices;                // 0x54
    int unknown58;
    VIZoneRoomSurface *surfaces;    // 0x5C
    VIVect3 *vertices;              // 0x60
};

int VIZoneRoom::Vertex(VIVect3 &v)
{
    vertices[numVertices++] = v;
    surfaces[current].numVertices++;
    return 0;
}
