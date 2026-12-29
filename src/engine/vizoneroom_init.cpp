// VIZoneRoom: clearing it, what it holds, and the planes of its doors. The class is partial.
#define VIPLANE_CTOR
#include "vimath.h"
#include "vicontainers.h"

struct VIZonePortal {
    VIPlane plane;              // 0x00
    int first;                  // 0x10: of its corners
    int count;                  // 0x14
    int unknown18[2];
};

class VIZoneRoom {
public:
    int Clear();
    int Init(int newPortals, int newVertices, unsigned int newSprite, unsigned int newPalette, VIBBox &newBounds);
    int CalcPortalPlane(int portal);
    int CalcDataSize();
    int Allocate();

    unsigned int flags;         // 0x00
    VIBBox bounds;              // 0x04
    int sprite;                 // 0x1C: -1 for none
    int stamp;                  // 0x20
    int renderStamp;            // 0x24
    unsigned int spriteID;      // 0x28
    int spriteTransfer;         // 0x2C: -1 for none
    unsigned int paletteID;     // 0x30
    int paletteTransfer;        // 0x34: -1 for none
    int tableTransfer;          // 0x38: -1 for none
    VIArray<int> actors;        // 0x3C
    VIArray<int> statics;       // 0x44
    int portal;                 // 0x4C: the next that is filled in
    int portalCount;            // 0x50
    int vertex;                 // 0x54
    int vertexCount;            // 0x58
    int portals;                // 0x5C: these are offsets until the data is there
    int vertices;               // 0x60
    int unknown64;              // 0x64
    int first;                  // 0x68: VISceneOccup
    int last;                   // 0x6C
    int dataSize;               // 0x70
    char *data;                 // 0x74
};

int VIZoneRoom::Clear()
{
    if (actors.Clear() < 0 || statics.Clear() < 0)
        return -1;
    if (data)
        delete[] data;
    flags = 0;
    bounds.min.Set(0.0f, 0.0f, 0.0f);
    bounds.max.Set(0.0f, 0.0f, 0.0f);
    sprite = -1;
    stamp = 0;
    renderStamp = 0;
    spriteID = 0;
    spriteTransfer = -1;
    paletteID = 0;
    paletteTransfer = -1;
    tableTransfer = -1;
    portal = 0;
    portalCount = 0;
    vertex = 0;
    vertexCount = 0;
    portals = 0;
    vertices = 0;
    unknown64 = -1;
    first = -1;
    last = -1;
    dataSize = 0;
    data = 0;
    return 0;
}

int VIZoneRoom::Init(int newPortals, int newVertices, unsigned int newSprite, unsigned int newPalette, VIBBox &newBounds)
{
    flags |= 2;
    bounds = newBounds;
    sprite = -1;
    spriteID = newSprite;
    paletteID = newPalette;
    portal = 0;
    portalCount = newPortals;
    vertex = 0;
    vertexCount = newVertices;
    if (CalcDataSize() < 0 || Allocate() < 0)
        return -1;
    portals = (int)data + portals;
    vertices = (int)data + vertices;
    return 0;
}

// The plane of a polygon with any number of corners, by the areas of its three shadows.
int VIZoneRoom::CalcPortalPlane(int index)
{
    VIPlane plane;
    VIVect3 previous;
    VIVect3 current;
    VIVect3 center;
    plane.n.Set(0.0f, 0.0f, 0.0f);
    plane.d = 0.0f;
    int i = ((VIZonePortal *)portals)[index].first;
    int end = i + ((VIZonePortal *)portals)[index].count;
    int before = end - 1;
    current = ((VIVect3 *)vertices)[before];
    for (; i != end; i++) {
        previous = current;
        current = ((VIVect3 *)vertices)[i];
        plane.n[0] += (current[1] - previous[1]) * (current[2] + previous[2]);
        plane.n[1] += (current[2] - previous[2]) * (current[0] + previous[0]);
        plane.n[2] += (current[0] - previous[0]) * (current[1] + previous[1]);
        center += current;
    }
    if (plane.n.Normalize() == 0.0f) {
        plane.d = 0.0f;
    } else {
        center *= 1.0f / ((VIZonePortal *)portals)[index].count;
        plane.d = -plane.n.Dot(center);
    }
    ((VIZonePortal *)portals)[index].plane = plane;
    return 0;
}
