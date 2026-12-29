// VIRaster: the triangles of a buffer that the point light reaches, cut up and drawn once more. The classes are partial.
#define VISPHERE_CENTER
#include "vicontainers.h"
#include "virastertess.h"

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];                   // 0x08
};
#define DMA_CNT 0x10
#define VIF_UNPACK 0x6C008000    // four words each, behind what is being drawn
#define VIF_MSCAL 0x14000000

// in the scratchpad
#define SPR_MODELVIEW (*(VIMatrix44 *)0x70000100)
#define SPR_LOCALLIGHT (*(VIVect3 *)0x70000190)     // where the point light is for the buffer
#define SPR_LIGHTPOSITION (*(VIVect3 *)0x700001C0)
#define SPR_LIGHTRADIUS (*(float *)0x700001CC)
#define SPR_PACKSCALE (*(float *)0x70000210)        // what the packed positions are multiplied with
#define SPR_POINTLIGHTS (*(unsigned char *)0x70000222)
#define SPR_BLEND (*(float *)0x70000228)

class VIMaterial {
public:
    int unknown0[3];
    int flags;                  // 0x0C: 0x20 for cutting up
    int unknown10[11];
    int depthSort;              // 0x3C
};

class VIMaterialPal {
public:
    int unknown0[2];
    VIArray<int> materials;     // 0x08
};

// The part of a buffer with one material.
struct VIPrimPart {
    int material;               // 0x00
    int stripCount;             // 0x04
    int start;                  // 0x08: in quadwords
    int size;                   // 0x0C: in quadwords
};

struct VIPrimStrip {
    int count;                  // 0x00
    VIBBox box;                 // 0x04
};

class VIPrimBuffer {
public:
    int unknown0[2];
    int type;                   // 0x08
    int unknownC[2];
    VIBBox box;                 // 0x14
    int unknown2C;
    VIVect4 packScale;          // 0x30
    int partCount;              // 0x40
    int unknown44[5];
    VIPrimPart *parts;          // 0x58
    VIPrimStrip *strips;        // 0x5C
    unsigned char *data;        // 0x60
};

struct VIColorPart {
    int material;               // 0x00
    int start;                  // 0x04: in quadwords
};

class VIColorBuffer {
public:
    int unknown0[3];
    int primBuffer;             // 0x0C: whose colours these are
    int partCount;              // 0x10
    int unknown14[4];
    VIColorPart *parts;         // 0x24
    unsigned char *data;        // 0x28
};

struct VIPackPosition {
    short x, y, z;

    void Unpack(VIVect3 &out) const { out.Set(x * SPR_PACKSCALE, y * SPR_PACKSCALE, z * SPR_PACKSCALE); }
};

struct VIPrimVertexPackVUNCG {
    int unknown0;
    VIPackPosition position;    // 0x04
    short translation;          // 0x0A
    int unknownC[5];
};

// What VIRasterTess makes: a fan of its vertices.
struct VITessPolygon {
    int count;                  // 0x00
    int first;                  // 0x04
};

union VIQWord {
    int i[4];
    float f[4];
};

class VIRaster {
public:
    int FlushDMABufferIfFull();
    int GetMaterialPalEntry(int pal, int entry)
    {
        entry = materialPals[pal]->materials[entry];
        return entry;
    }
    int MaterialHasDepthSort(int material) { return ((VIMaterial *)material)->depthSort == 0; }
    int UploadPreTrans(_sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int UploadMatrices(_sceDmaTag **tag);
    int CalcMatrices();
    int AddMaterial(int material, _sceDmaTag **tag);
    int DrawPrimBuffer(int index, int palette, unsigned int flags);
    int DrawPrimBuffer(int index, int colors, int palette, unsigned int flags);
    int DrawPrimBufferVUNC(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNC(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNC(int index, int colors, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNCG(int index, int palette, unsigned int flags);
    int DrawPrimBufferTessPackVUNCG(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNBW(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVU(int index, int palette, float blend, unsigned int flags);

    int TessTriangle(VIVect3 &a, VIVect3 &b, VIVect3 &c, VIPrimVertexPackVUNCG *va, VIPrimVertexPackVUNCG *vb, VIPrimVertexPackVUNCG *vc);

    static int RStrip5Offset;

    int unknown0[15];
    int tessellate;             // 0x3C
    int unknown40[0x3D1];
    int polygonCount;           // 0xF84
    VITessPolygon polygons[64]; // 0xF88
    VITessVertex vertices[1];   // 0x1188
    char pad11B8[0x45C8 - 0x11B8];
    int pointLit;               // 0x45C8
    char pad45CC[0x45E0 - 0x45CC];
    int lightsDirty;            // 0x45E0
    int matrixDirty;            // 0x45E4
    int preTranslated;          // 0x45E8
    char pad45EC[0x49EC - 0x45EC];
    VIVect3 origin;             // 0x49EC
    VIVect3 translations[32];   // 0x49F8
    VIPool<VIPrimBuffer *> primBuffers;     // 0x4B78
    char pad4B90[0x4B9C - 0x4B90];
    VIPool<VIColorBuffer *> colorBuffers;   // 0x4B9C
    char pad4BB4[0x4BE4 - 0x4BB4];
    VIPool<VIMaterialPal *> materialPals;   // 0x4BE4
    char pad4BFC[0x4C24 - 0x4BFC];
    _sceDmaTag *dmaTag;         // 0x4C24
    char pad4C28[0x4C4C - 0x4C28];
    int microcode;              // 0x4C4C: which is loaded, 1 for this one
};

// The box around a sphere.
static inline void Enclose(VIBBox &box, const VISphere &s)
{
    VIVect3 &min = box.min;
    min = s.c;
    {
        float r = s.r;
        min.x -= r;
        min.y -= r;
        min.z -= r;
    }
    VIVect3 &max = box.max;
    max = s.c;
    {
        float r = s.r;
        max.x += r;
        max.y += r;
        max.z += r;
    }
}

// Always 0.
int VIRaster::DrawPrimBufferTessPackVUNCG(int index, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    if (SPR_POINTLIGHTS && tessellate) {
        VIBBox reach;
        VIVect3 points[3];
        SPR_MODELVIEW.Mul(SPR_LIGHTPOSITION, points[0]);
        Enclose(reach, VISphere(points[0] + origin, SPR_LIGHTRADIUS));
        if (reach.Intersects(buffer->box)) {
            int i, strip = 0, k;
            VIBBox near;
            VIBBox triangle;
            Enclose(near, VISphere(points[0], SPR_LIGHTRADIUS));
            unsigned char *from = buffer->data;
            for (i = 0; i < buffer->partCount; i++) {
                int material = buffer->parts[i].material;
                material = GetMaterialPalEntry(palette, material);
                int opaque = MaterialHasDepthSort(material);
                if (((VIMaterial *)material)->flags & 0x20 && (opaque ? flags & 1 : flags & 2)) {
                    AddMaterial(material, &dmaTag);
                    for (k = 0; k < buffer->parts[i].stripCount; k++) {
                        if (reach.Intersects(buffer->strips[strip].box)) {
                            VIPrimVertexPackVUNCG *first, *second, *third;
                            from += 0x20;
                            second = (VIPrimVertexPackVUNCG *)from;
                            from += 0x20;
                            second->position.Unpack(points[1]);
                            points[1] += translations[second->translation];
                            third = (VIPrimVertexPackVUNCG *)from;
                            from += 0x20;
                            third->position.Unpack(points[2]);
                            points[2] += translations[third->translation];
                            for (int j = 2; j < buffer->strips[strip].count; j++) {
                                first = second;
                                second = third;
                                third = (VIPrimVertexPackVUNCG *)from;
                                from += 0x20;
                                points[0] = points[1];
                                points[1] = points[2];
                                third->position.Unpack(points[2]);
                                points[2] += translations[third->translation];
                                triangle.Init(3, points);
                                if (near.Intersects(triangle)) {
                                    if (!(j & 1))
                                        TessTriangle(points[0], points[1], points[2], first, second, third);
                                    else
                                        TessTriangle(points[2], points[1], points[0], third, second, first);
                                    for (int p = 0; p < polygonCount; p++) {
                                        _sceDmaTag *&tag = dmaTag;
                                        int size = polygons[p].count * 4 + 3;
                                        tag->id = DMA_CNT;
                                        tag->next = 0;
                                        VIQWord *to = (VIQWord *)(tag + 1);
                                        tag->count = size;
                                        tag += size + 1;
                                        to->i[0] = 0;
                                        to->i[1] = 0;
                                        to->i[2] = 0;
                                        to->i[3] = (polygons[p].count * 4 + 1) << 16 | VIF_UNPACK;
                                        to++;
                                        to->i[0] = polygons[p].count;
                                        to->i[1] = 0;
                                        to->i[2] = 0;
                                        to->i[3] = 0;
                                        to++;
                                        VITessVertex *polygon = &vertices[polygons[p].first];
                                        for (int n = 0; n < polygons[p].count; n++) {
                                            const VITessVertex *vertex = &polygon[n];
                                            to->f[0] = vertex->position.x;
                                            to->f[1] = vertex->position.y;
                                            to->f[2] = vertex->position.z;
                                            to->f[3] = 1.0f;
                                            to++;
                                            to->f[0] = vertex->uv.x;
                                            to->f[1] = vertex->uv.y;
                                            to->f[2] = 1.0f;
                                            to->i[3] = 0;
                                            to++;
                                            to->f[0] = vertex->normal.x;
                                            to->f[1] = vertex->normal.y;
                                            to->f[2] = vertex->normal.z;
                                            to->i[3] = 0;
                                            to++;
                                            to->f[0] = vertex->color.r;
                                            to->f[1] = vertex->color.g;
                                            to->f[2] = vertex->color.b;
                                            to->f[3] = vertex->color.a;
                                            to++;
                                        }
                                        to->i[0] = 0;
                                        to->i[1] = 0;
                                        to->i[2] = 0;
                                        to->i[3] = RStrip5Offset | VIF_MSCAL;
                                        FlushDMABufferIfFull();
                                    }
                                }
                            }
                            from += 0x10;
                        } else {
                            from += buffer->strips[strip].count * 0x20 + 0x30;
                        }
                        strip++;
                    }
                } else {
                    strip += buffer->parts[i].stripCount;
                    from += buffer->parts[i].size * 16;
                }
            }
        }
    }
    return 0;
}
