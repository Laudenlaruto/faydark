// VIRaster::TessTriangle: unpacks a triangle and cuts it up. The classes are partial.
#include "virastertess.h"

// in the scratchpad: what the packed numbers are multiplied with
#define SPR_UVSCALE (*(float *)0x70000214)
#define SPR_NORMALSCALE (*(float *)0x70000218)
#define SPR_COLORSCALE (*(float *)0x7000021C)

struct VIPackUV {
    short x, y;

    void Unpack(VIVect2 &out) const { out.Set(x * SPR_UVSCALE, y * SPR_UVSCALE); }
};

struct VIPackNormal {
    signed char x, y, z, unused;

    void Unpack(VIVect3 &out) const { out.Set(x * SPR_NORMALSCALE, y * SPR_NORMALSCALE, z * SPR_NORMALSCALE); }
};

struct VIPackColor {
    signed char r, g, b, a;

    void Unpack(VIColor32F &out) const { out.Set(r * SPR_COLORSCALE, g * SPR_COLORSCALE, b * SPR_COLORSCALE, a * SPR_COLORSCALE); }
};

struct VIPrimVertexPackVUNCG {
    VIVect3 position;           // 0x00
    VIPackUV uv;                // 0x0C
    int unknown10[2];
    VIPackNormal normal;        // 0x18
    VIPackColor color;          // 0x1C
};

class VIRaster {
public:
    int TessTriangle(VIVect3 &a, VIVect3 &b, VIVect3 &c, VIPrimVertexPackVUNCG *va, VIPrimVertexPackVUNCG *vb, VIPrimVertexPackVUNCG *vc);

    int unknown0[16];
    VIRasterTess tess;          // 0x40
};

static inline void Unpack(VITessVertex &out, const VIVect3 &position, const VIPrimVertexPackVUNCG *in)
{
    out.position = position;
    in->uv.Unpack(out.uv);
    in->normal.Unpack(out.normal);
    in->color.Unpack(out.color);
    out.position.AddScaled(out.normal, 0.01f);
}

int VIRaster::TessTriangle(VIVect3 &a, VIVect3 &b, VIVect3 &c, VIPrimVertexPackVUNCG *va, VIPrimVertexPackVUNCG *vb, VIPrimVertexPackVUNCG *vc)
{
    VITessVertex vertices[3];
    Unpack(vertices[0], a, va);
    Unpack(vertices[1], b, vb);
    Unpack(vertices[2], c, vc);
    return tess.Tessellate(3, vertices);
}
