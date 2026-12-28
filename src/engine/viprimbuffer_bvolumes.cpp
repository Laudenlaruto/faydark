// VIPrimBuffer: the bounding boxes of the strips and of the whole buffer. The classes are partial.
#define VIBBOX_CTOR
#include "vimath.h"

union VIQWord {
    unsigned int w[4];
    float f[4];
};

struct VIVect3S16 {
    short x, y, z;
};

enum VIPrimBufferType {
    PRIMBUFFER_VUNC,
    PRIMBUFFER_PACKVUNC = 2,
    PRIMBUFFER_PACKVUNCG = 4,
    PRIMBUFFER_PACKVUNBW = 5,
    PRIMBUFFER_PACKVU = 8
};

class VIPrimBuffer {
public:
    struct Material {
        int material;           // 0x00
        int strips;             // 0x04
        int start;
        int unknownC;
    };

    struct Strip {
        int count;              // 0x00
        VIBBox box;             // 0x04
    };

    // How a vertex begins: a VIF unpack code, the position, and the number of its group.
    struct VertexPack {
        unsigned int code;      // 0x00
        VIVect3S16 at;          // 0x04
        short group;            // 0x0A
    };

    int CalcBVolumes(int numGroups, VIVect3 *groups);

    char pad0[8];
    int type;                   // 0x08
    char padC[0x14 - 0xC];
    VIBBox box;                 // 0x14
    char pad2C[0x30 - 0x2C];
    float scaleAt;              // 0x30
    float scaleUV;              // 0x34
    char pad38[0x40 - 0x38];
    int numMaterials;           // 0x40
    int pad44;
    int numStrips;              // 0x48
    int pad4C;
    int numQWords;              // 0x50
    int pad54;
    Material *materials;        // 0x58
    Strip *strips;              // 0x5C
    VIQWord *data;              // 0x60
};

int VIPrimBuffer::CalcBVolumes(int numGroups, VIVect3 *groups)
{
    VIBBox materialBox, stripBox;
    int strip = 0;
    int firstMaterial = 1;
    VIQWord *p = data;

    for (int m = 0; m < numMaterials; m++) {
        int left = materials[m].strips;
        int firstStrip = 1;
        while (left) {
            int first = 1;
            int count = strips[strip].count;
            switch (type) {
            case PRIMBUFFER_VUNC:
            case PRIMBUFFER_PACKVUNC:
            case PRIMBUFFER_PACKVUNCG:
            case PRIMBUFFER_PACKVUNBW:
            case PRIMBUFFER_PACKVU:
                p += 2;
                break;
            default:
                return -1;
            }
            while (count) {
                switch (type) {
                case PRIMBUFFER_VUNC: {
                    VIVect3 at;
                    at = *(VIVect3 *)p;
                    stripBox.Bound(first, at);
                    p += 4;
                    break;
                }
                case PRIMBUFFER_PACKVUNC: {
                    VIVect3S16 *from = &((VertexPack *)p)->at;
                    VIVect3 at;
                    at.Set(from->x * scaleAt, from->y * scaleAt, from->z * scaleAt);
                    stripBox.Bound(first, at);
                    p += 2;
                    break;
                }
                case PRIMBUFFER_PACKVUNCG: {
                    VIVect3S16 *from = &((VertexPack *)p)->at;
                    VIVect3 at;
                    at.Set(from->x * scaleAt, from->y * scaleAt, from->z * scaleAt);
                    at += groups[((VertexPack *)p)->group];
                    stripBox.Bound(first, at);
                    p += 2;
                    break;
                }
                case PRIMBUFFER_PACKVUNBW: {
                    VIVect3S16 *from = &((VertexPack *)p)->at;
                    VIVect3 at;
                    at.Set(from->x * scaleAt, from->y * scaleAt, from->z * scaleAt);
                    stripBox.Bound(first, at);
                    p += 2;
                    break;
                }
                case PRIMBUFFER_PACKVU: {
                    VIVect3S16 *from = &((VertexPack *)p)->at;
                    VIVect3 at;
                    at.Set(from->x * scaleAt, from->y * scaleAt, from->z * scaleAt);
                    stripBox.Bound(first, at);
                    p++;
                    break;
                }
                default:
                    return -1;
                }
                first = 0;
                count--;
            }
            switch (type) {
            case PRIMBUFFER_VUNC:
                p++;
                break;
            case PRIMBUFFER_PACKVUNC:
                p++;
                break;
            case PRIMBUFFER_PACKVUNCG:
                p++;
                break;
            case PRIMBUFFER_PACKVUNBW:
                p++;
                break;
            case PRIMBUFFER_PACKVU:
                p++;
                break;
            default:
                return -1;
            }
            strips[strip].box = stripBox;
            if (firstStrip) {
                materialBox = stripBox;
                firstStrip = 0;
            } else {
                materialBox.Union(materialBox, stripBox);
            }
            left--;
            strip++;
        }
        if (firstMaterial) {
            box = materialBox;
            firstMaterial = 0;
        } else {
            box.Union(box, materialBox);
        }
    }
    return 0;
}
