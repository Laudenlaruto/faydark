// VICollBuffer: the bounding boxes of the strips, the groups and the whole buffer. The class is partial.
#define VIBBOX_CTOR
#include "vimath.h"

enum VICollBufferType { COLLBUFFER_V, COLLBUFFER_PACKV, COLLBUFFER_VGF, COLLBUFFER_PACKVGF };

struct VIVect3S16 {
    short x, y, z;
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
        char flags;             // 0x07
    };

    int CalcBVolumes(int numGroups, VIVect3 *groups);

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

int VICollBuffer::CalcBVolumes(int numGroups, VIVect3 *groups)
{
    VIBBox faceBox, stripBox;
    int f, strip, left, vertex;
    int firstFace = 1;
    strip = 0;
    vertex = 0;

    for (f = 0; f < numFaces; f++) {
        int first = 1;
        left = faces[f].strips;
        while (left) {
            int count = strips[strip].count;
            int firstInStrip = 1;
            while (count) {
                switch (type) {
                case COLLBUFFER_V: {
                    VIVect3 *at = &((VIVect3 *)vertices)[vertex];
                    faceBox.Bound(first, *at);
                    stripBox.Bound(firstInStrip, *at);
                    first = 0;
                    firstInStrip = 0;
                    break;
                }
                case COLLBUFFER_PACKV: {
                    VIVect3S16 *from = &((VIVect3S16 *)vertices)[vertex];
                    VIVect3 at;
                    at.Set(from->x * scale, from->y * scale, from->z * scale);
                    faceBox.Bound(first, at);
                    stripBox.Bound(firstInStrip, at);
                    first = 0;
                    firstInStrip = 0;
                    break;
                }
                case COLLBUFFER_PACKVGF: {
                    VertexPackVGF *from = &((VertexPackVGF *)vertices)[vertex];
                    VIVect3 at;
                    at.Set(from->at.x * scale, from->at.y * scale, from->at.z * scale);
                    at += groups[from->group];
                    faceBox.Bound(first, at);
                    stripBox.Bound(firstInStrip, at);
                    first = 0;
                    firstInStrip = 0;
                    break;
                }
                default:
                    return -1;
                }
                count--;
                vertex++;
            }
            strips[strip].box = stripBox;
            left--;
            strip++;
        }
        faces[f].box = faceBox;
        if (firstFace) {
            box = faceBox;
            firstFace = 0;
        } else {
            box.Union(box, faceBox);
        }
    }
    return 0;
}
