// VIRaster: vertices written one at a time, and the end of a strip or fan of them. The class is partial.
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;
};

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];
};

union VIVertexWord {
    float f[4];
    int i[4];
};

class VIRaster {
public:
    int Vertex(const VIVect2I &at);
    int Vertex(const VIVect2 &at);
    int Vertex(const VIVect3 &at);
    int EndTriStrip();
    int EndTriFan();
    void FlushDMABufferIfFull();

    static int RStripOffset;
    static int RFanOffset;

    int unknown0[3];
    VIVect2 uv;                 // 0x000C
    VIVect3 normal;             // 0x0014
    VIColor32F color;           // 0x0020
    int vertexCount;            // 0x0030
    VIVertexWord *vertex;       // 0x0034
    VIVertexWord *first;        // 0x0038
    char pad3C[0x4544 - 0x3C];
    float middleX;              // 0x4544
    float middleY;              // 0x4548
    float scaleX;               // 0x454C
    float scaleY;               // 0x4550
    char pad4554[0x45DC - 0x4554];
    int building;               // 0x45DC
    char pad45E0[0x4C24 - 0x45E0];
    _sceDmaTag *dmaTag;         // 0x4C24
};

int VIRaster::Vertex(const VIVect2I &at)
{
    vertex->f[0] = (at.x - middleX + 0.5f) * scaleX;
    vertex->f[1] = (at.y - middleY + 0.5f) * -scaleY;
    vertex->f[2] = 0.0f;
    vertex->f[3] = 1.0f;
    vertex++;
    vertex->f[0] = uv.x;
    vertex->f[1] = uv.y;
    vertex->f[2] = 1.0f;
    vertex->f[3] = 0.0f;
    vertex++;
    vertex->f[0] = normal.x;
    vertex->f[1] = normal.y;
    vertex->f[2] = normal.z;
    vertex->f[3] = 0.0f;
    vertex++;
    vertex->f[0] = color.r;
    vertex->f[1] = color.g;
    vertex->f[2] = color.b;
    vertex->f[3] = color.a;
    vertex++;
    vertexCount++;
    return 0;
}

int VIRaster::Vertex(const VIVect2 &at)
{
    vertex->f[0] = (at.x - middleX + 0.5f) * scaleX;
    vertex->f[1] = (at.y - middleY + 0.5f) * -scaleY;
    vertex->f[2] = 0.0f;
    vertex->f[3] = 1.0f;
    vertex++;
    vertex->f[0] = uv.x;
    vertex->f[1] = uv.y;
    vertex->f[2] = 1.0f;
    vertex->f[3] = 0.0f;
    vertex++;
    vertex->f[0] = normal.x;
    vertex->f[1] = normal.y;
    vertex->f[2] = normal.z;
    vertex->f[3] = 0.0f;
    vertex++;
    vertex->f[0] = color.r;
    vertex->f[1] = color.g;
    vertex->f[2] = color.b;
    vertex->f[3] = color.a;
    vertex++;
    vertexCount++;
    return 0;
}

int VIRaster::Vertex(const VIVect3 &at)
{
    vertex->f[0] = at.x;
    vertex->f[1] = at.y;
    vertex->f[2] = at.z;
    vertex->f[3] = 1.0f;
    vertex++;
    vertex->f[0] = uv.x;
    vertex->f[1] = uv.y;
    vertex->f[2] = 1.0f;
    vertex->f[3] = 0.0f;
    vertex++;
    vertex->f[0] = normal.x;
    vertex->f[1] = normal.y;
    vertex->f[2] = normal.z;
    vertex->f[3] = 0.0f;
    vertex++;
    vertex->f[0] = color.r;
    vertex->f[1] = color.g;
    vertex->f[2] = color.b;
    vertex->f[3] = color.a;
    vertex++;
    vertexCount++;
    return 0;
}

// A tag of that many quadwords, which are behind it already.
static inline void EndTag(_sceDmaTag **tag, int count)
{
    (*tag)->id = 0x10;
    (*tag)->next = 0;
    (*tag)->count = count;
    *tag += count + 1;
}

int VIRaster::EndTriStrip()
{
    vertex->i[0] = 0;
    vertex->i[1] = 0;
    vertex->i[2] = 0;
    vertex->i[3] = RStripOffset | 0x14000000;
    vertex++;
    int count = vertex - first;
    vertex = first;
    vertex->i[0] = 0;
    vertex->i[1] = 0;
    vertex->i[2] = 0;
    vertex->i[3] = (count - 2) << 16 | 0x6C008000;
    vertex++;
    vertex->i[0] = vertexCount;
    vertex->i[1] = 0;
    vertex->i[2] = 0;
    vertex->i[3] = 0;
    vertex++;
    EndTag(&dmaTag, count);
    building = 0;
    FlushDMABufferIfFull();
    return 0;
}

int VIRaster::EndTriFan()
{
    vertex->i[0] = 0;
    vertex->i[1] = 0;
    vertex->i[2] = 0;
    vertex->i[3] = RFanOffset | 0x14000000;
    vertex++;
    int count = vertex - first;
    vertex = first;
    vertex->i[0] = 0;
    vertex->i[1] = 0;
    vertex->i[2] = 0;
    vertex->i[3] = (count - 2) << 16 | 0x6C008000;
    vertex++;
    vertex->i[0] = vertexCount;
    vertex->i[1] = 0;
    vertex->i[2] = 0;
    vertex->i[3] = 0;
    vertex++;
    EndTag(&dmaTag, count);
    building = 0;
    FlushDMABufferIfFull();
    return 0;
}
