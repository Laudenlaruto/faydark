// VICollide: the triangles of a packed collision buffer (positions with a group each) that a query's box meets. The classes are partial.
#define VIBBOX_CTOR
#include "vimath.h"

struct VIVect3S16 {
    short x, y, z;
};

class VIQueryTriList {
public:
    int Intersect(int material, const VIVect3 &a, const VIVect3 &b, const VIVect3 &c);
};

class VICollBuffer {
public:
    struct Face {
        int strips;             // 0x00
        int vertices;           // 0x04
        VIBBox box;             // 0x08
    };

    struct Strip {
        short material;         // 0x00
        short count;            // 0x02
        VIBBox box;             // 0x04
    };

    struct VertexPackVGF {
        VIVect3S16 at;          // 0x00
        signed char group;      // 0x06
        signed char material;     // 0x07
    };

    char pad0[8];
    int type;                   // 0x08
    int fC;
    float scale;                // 0x10
    VIBBox box;                 // 0x14
    int numFaces;               // 0x2C
    int stripsMax;              // 0x30
    int numStrips;              // 0x34
    int verticesMax;            // 0x38
    int numVertices;            // 0x3C
    int facesMax;               // 0x40
    Face *faces;                // 0x44
    Strip *strips;              // 0x48
    void *vertices;             // 0x4C
};

class VICollide {
public:
    int QueryBufferPackVGF(const VIBBox &world, const VIBBox &local, VIQueryTriList &list, VICollBuffer &buffer);

    char pad0[0x10];
    VIMatrix44 matrix;          // 0x10
    char pad50[0x90 - 0x50];
    VIVect3 groups[32];         // 0x90
};

int VICollide::QueryBufferPackVGF(const VIBBox &world, const VIBBox &local, VIQueryTriList &list, VICollBuffer &buffer)
{
    VIVect3 at, a, b, c;
    int strip, vertex, f, left, count, flip;
    VICollBuffer::VertexPackVGF *vertices = (VICollBuffer::VertexPackVGF *)buffer.vertices;
    strip = 0;
    vertex = 0;

    for (f = 0; f < buffer.numFaces; f++) {
        if (local.Intersects(buffer.faces[f].box)) {
            left = buffer.faces[f].strips;
            while (left) {
                if (local.Intersects(buffer.strips[strip].box)) {
                    flip = 0;
                    count = buffer.strips[strip].count;
                    count -= 2;
                    VICollBuffer::VertexPackVGF *first = &vertices[vertex];
                    at.Set(first->at.x * buffer.scale, first->at.y * buffer.scale, first->at.z * buffer.scale);
                    at += groups[first->group];
                    matrix.Mul(at, b);
                    vertex++;
                    VICollBuffer::VertexPackVGF *second = &vertices[vertex];
                    at.Set(second->at.x * buffer.scale, second->at.y * buffer.scale, second->at.z * buffer.scale);
                    at += groups[second->group];
                    matrix.Mul(at, c);
                    vertex++;
                    while (count) {
                        a = b;
                        b = c;
                        VICollBuffer::VertexPackVGF *from = &vertices[vertex];
                        at.Set(from->at.x * buffer.scale, from->at.y * buffer.scale, from->at.z * buffer.scale);
                        at += groups[from->group];
                        matrix.Mul(at, c);
                        vertex++;
                        int material = from->material;
                        if (!flip) {
                            if (list.Intersect(material, a, b, c) < 0)
                                return -1;
                        } else {
                            if (list.Intersect(material, b, a, c) < 0)
                                return -1;
                        }
                        flip = 1 - flip;
                        count--;
                    }
                } else {
                    vertex += buffer.strips[strip].count;
                }
                strip++;
                left--;
            }
        } else {
            strip += buffer.faces[f].strips;
            vertex += buffer.faces[f].vertices;
        }
    }
    return 0;
}
