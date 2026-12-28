// VICollBuffer: setting one up, and its vertices. The class is partial.
#include "vimath.h"

enum VICollBufferType { COLLBUFFER_V, COLLBUFFER_PACKV, COLLBUFFER_VGF, COLLBUFFER_PACKVGF };

class VICollBuffer {
public:
    struct Strip {
        short unknown0;
        unsigned short count;   // 0x02
        int unknown4[6];
    };

    struct Face {
        int strips;             // 0x00
        int vertices;           // 0x04
        int unknown8[6];
    };

    int Init(VICollBufferType newType, int newStrips, int newVertices, int newFaces);
    int CalcDataSize();
    int Allocate();
    int Vertex(VIVect3 &v);
    int End();

    char pad0[8];
    int type;                   // 0x08
    char padC[44 - 12];
    int face;                   // 0x2C
    int stripsMax;              // 0x30
    int strip;                  // 0x34
    int verticesMax;            // 0x38
    int vertex;                 // 0x3C
    int facesMax;               // 0x40
    Face *faces;                // 0x44
    Strip *strips;              // 0x48
    VIVect3 *vertices;          // 0x4C
    char pad50[88 - 80];
    int data;                   // 0x58
};

int VICollBuffer::Init(VICollBufferType newType, int newStrips, int newVertices, int newFaces)
{
    stripsMax = newStrips;
    verticesMax = newVertices;
    facesMax = newFaces;
    type = newType;
    if (newType == COLLBUFFER_VGF)
        type = COLLBUFFER_PACKVGF;
    if (CalcDataSize() < 0 || Allocate() < 0)
        return -1;
    faces = (Face *)(data + (int)faces);
    strips = (Strip *)(data + (int)strips);
    vertices = (VIVect3 *)(data + (int)vertices);
    return 0;
}

int VICollBuffer::Vertex(VIVect3 &v)
{
    if (type != COLLBUFFER_V)
        return -1;
    vertices[vertex] = v;
    vertex++;
    strips[strip].count++;
    return 0;
}

int VICollBuffer::End()
{
    switch (type) {
    case COLLBUFFER_V:
        faces[face].strips++;
        faces[face].vertices += (short)strips[strip].count;
        strip++;
        break;
    case COLLBUFFER_PACKV:
        faces[face].strips++;
        faces[face].vertices += (short)strips[strip].count;
        strip++;
        break;
    case COLLBUFFER_PACKVGF:
        faces[face].strips++;
        faces[face].vertices += (short)strips[strip].count;
        strip++;
        break;
    default:
        return -1;
    }
    return 0;
}
