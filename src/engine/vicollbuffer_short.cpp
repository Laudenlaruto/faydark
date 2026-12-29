// VICollBuffer: its vertices of 16 bits, and how much memory the tables need. The class is partial.
#include "vimath.h"

struct VIVect3S16 {
    short x, y, z;

    VIVect3S16 &operator=(const VIVect3S16 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};

struct VICollPrimGroup {
    int unknown[8];
};

struct VICollVertexGroup {
    unsigned short first;       // 0x00
    unsigned short count;       // 0x02
    int unknown4[6];
};

struct VICollVertex {
    short x, y, z;              // 0x00
    signed char vertexGroup;    // 0x06
    signed char floraType;      // 0x07
};

class VICollBuffer {
public:
    enum Format { COLL_FLOAT, COLL_SHORT, COLL_PACKED = 3 };

    int Vertex(VIVect3S16 &at);
    int CalcDataSize();

    int unknown0[2];
    int format;                 // 0x08
    int unknownC[9];
    int primGroupCount;         // 0x30
    int vertexGroup;            // 0x34
    int vertexGroupCount;       // 0x38
    int vertex;                 // 0x3C
    int vertexCount;            // 0x40
    int primGroups;             // 0x44: these are offsets until the data is locked
    int vertexGroups;           // 0x48
    int vertices;               // 0x4C
    signed char currentGroup;   // 0x50
    signed char currentFlora;   // 0x51
    int dataSize;               // 0x54
};

int VICollBuffer::Vertex(VIVect3S16 &at)
{
    switch (format) {
    case COLL_SHORT:
        ((VIVect3S16 *)vertices)[vertex] = at;
        vertex++;
        ((VICollVertexGroup *)vertexGroups)[vertexGroup].count++;
        break;
    case COLL_PACKED: {
        VICollVertex *packed = (VICollVertex *)vertices;
        VICollVertex &to = packed[vertex];
        to.x = at.x;
        to.y = at.y;
        to.z = at.z;
        to.vertexGroup = currentGroup;
        packed[vertex].floraType = currentFlora;
        vertex++;
        ((VICollVertexGroup *)vertexGroups)[vertexGroup].count++;
        break;
    }
    default:
        return -1;
    }
    return 0;
}

int VICollBuffer::CalcDataSize()
{
    switch (format) {
    case COLL_FLOAT:
        primGroups = 0;
        vertexGroups = primGroupCount * sizeof(VICollPrimGroup);
        vertices = vertexGroups + vertexGroupCount * sizeof(VICollVertexGroup);
        dataSize = vertices + vertexCount * sizeof(VIVect3);
        break;
    case COLL_SHORT:
        primGroups = 0;
        vertexGroups = primGroupCount * sizeof(VICollPrimGroup);
        vertices = vertexGroups + vertexGroupCount * sizeof(VICollVertexGroup);
        dataSize = vertices + vertexCount * sizeof(VIVect3S16);
        break;
    case COLL_PACKED:
        primGroups = 0;
        vertexGroups = primGroupCount * sizeof(VICollPrimGroup);
        vertices = vertexGroups + vertexGroupCount * sizeof(VICollVertexGroup);
        dataSize = vertices + vertexCount * sizeof(VICollVertex);
        break;
    default:
        return -1;
    }
    return 0;
}
