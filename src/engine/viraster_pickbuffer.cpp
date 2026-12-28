// VIRaster: which triangle of a primitive buffer a line hits first, and the color it has there. The classes are partial.
#include "vimath.h"

struct VIVect3S16 {
    short x, y, z;
};

struct VIColor32F {
    float r, g, b, a;
};

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
    void Set(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32 &operator=(const VIColor32F &c)
    {
        r = (unsigned int)(c.r * 255.0f + 0.5f);
        g = (unsigned int)(c.g * 255.0f + 0.5f);
        b = (unsigned int)(c.b * 255.0f + 0.5f);
        a = (unsigned int)(c.a * 255.0f + 0.5f);
        return *this;
    }
    // the colors of a packed buffer go up to 128
    void Unpack(const VIColor32 &c) { r = c.r * 2; g = c.g * 2; b = c.b * 2; a = c.a * 2; }
};

union VIQWord {
    unsigned int w[4];
    float f[4];
};

static inline void Unpack(const VIVect3S16 &from, const float &scale, VIVect3 &to)
{
    to.Set(from.x * scale, from.y * scale, from.z * scale);
}

class VIPickSegment;

template <class T> class VIArray {
public:
    T &operator[](int i) const { return items[i]; }

    int size;                   // 0x00
    T *items;                   // 0x04
};

class VIMaterialPal {
public:
    int unknown0[2];
    VIArray<int> materials;     // 0x08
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

    // The vertices as they are sent: VIF unpack codes and the data they are for.
    struct VertexPackVUNC {
        unsigned int code;      // 0x00
        VIVect3S16 at;          // 0x04
        short group;            // 0x0A
        int unknownC[4];
        VIColor32 color;        // 0x1C
    };

    struct VertexVUNC {
        VIQWord at;             // 0x00
        VIQWord uv;             // 0x10
        VIQWord normal;         // 0x20
        VIColor32F color;       // 0x30
    };

    char pad0[0x14];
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

class VIColorBuffer {
public:
    char pad0[0x2C];
    VIQWord *data;              // 0x2C: four colors in each
};

class VIRaster {
public:
    int Cull(VIPickSegment &segment, VIBBox &box);
    int Pick(VIPickSegment &segment, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int CalcHitColor(VIPickSegment &segment, VIVect3 &a, VIVect3 &b, VIVect3 &c, VIColor32 &colorA, VIColor32 &colorB, VIColor32 &colorC);
    int PickPrimBufferVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);
    int PickPrimBufferPackVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);
    int PickPrimBufferPackVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIColorBuffer &colors, VIMaterialPal &pal);
    int PickPrimBufferPackVUNCG(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);

    char pad0[0x49F8];
    VIVect3 translations[32];   // 0x49F8: of the vertex groups
};

int VIRaster::PickPrimBufferVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal)
{
    VIVect3 a, b, c;
    VIColor32 colorA, colorB, colorC;
    int hit = 0;
    int m, strip, left, count, flip, material;
    VIQWord *data;

    data = buffer.data;
    strip = 0;
    for (m = 0; m < buffer.numMaterials; m++) {
        material = buffer.materials[m].material;
        left = buffer.materials[m].strips;
        material = pal.materials[material];
        while (left) {
            if (!Cull(segment, buffer.strips[strip].box)) {
                data += 2;
                flip = 0;
                b.Set(((VIPrimBuffer::VertexVUNC *)data)->at.f[0], ((VIPrimBuffer::VertexVUNC *)data)->at.f[1], ((VIPrimBuffer::VertexVUNC *)data)->at.f[2]);
                colorB = ((VIPrimBuffer::VertexVUNC *)data)->color;
                data += 4;
                c.Set(((VIPrimBuffer::VertexVUNC *)data)->at.f[0], ((VIPrimBuffer::VertexVUNC *)data)->at.f[1], ((VIPrimBuffer::VertexVUNC *)data)->at.f[2]);
                colorC = ((VIPrimBuffer::VertexVUNC *)data)->color;
                data += 4;
                count = buffer.strips[strip].count;
                count -= 2;
                while (count) {
                    a = b;
                    b = c;
                    colorA = colorB;
                    colorB = colorC;
                    c.Set(((VIPrimBuffer::VertexVUNC *)data)->at.f[0], ((VIPrimBuffer::VertexVUNC *)data)->at.f[1], ((VIPrimBuffer::VertexVUNC *)data)->at.f[2]);
                    colorC = ((VIPrimBuffer::VertexVUNC *)data)->color;
                    data += 4;
                    if (!flip) {
                        if (Pick(segment, material, a, b, c)) {
                            CalcHitColor(segment, a, b, c, colorA, colorB, colorC);
                            hit = 1;
                        }
                    } else {
                        if (Pick(segment, material, b, a, c)) {
                            CalcHitColor(segment, b, a, c, colorB, colorA, colorC);
                            hit = 1;
                        }
                    }
                    flip = 1 - flip;
                    count--;
                }
                data++;
                strip++;
                left--;
            } else {
                data += buffer.strips[strip].count * 4 + 3;
                strip++;
                left--;
            }
        }
    }
    return hit;
}

int VIRaster::PickPrimBufferPackVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal)
{
    VIVect3 a, b, c;
    VIColor32 colorA, colorB, colorC;
    int hit = 0;
    int m, strip, left, count, flip, material;
    VIQWord *data;

    data = buffer.data;
    strip = 0;
    for (m = 0; m < buffer.numMaterials; m++) {
        material = buffer.materials[m].material;
        left = buffer.materials[m].strips;
        material = pal.materials[material];
        while (left) {
            if (!Cull(segment, buffer.strips[strip].box)) {
                data += 2;
                flip = 0;
                Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->at, buffer.scaleAt, b);
                colorB.Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->color);
                data += 2;
                Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->at, buffer.scaleAt, c);
                colorC.Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->color);
                data += 2;
                count = buffer.strips[strip].count;
                count -= 2;
                VIPrimBuffer::VertexPackVUNC *from = (VIPrimBuffer::VertexPackVUNC *)data;
                while (count) {
                    a = b;
                    b = c;
                    colorA = colorB;
                    colorB = colorC;
                    Unpack(from->at, buffer.scaleAt, c);
                    colorC.Unpack(from->color);
                    from++;
                    data += 2;
                    if (!flip) {
                        if (Pick(segment, material, a, b, c)) {
                            CalcHitColor(segment, a, b, c, colorA, colorB, colorC);
                            hit = 1;
                        }
                    } else {
                        if (Pick(segment, material, b, a, c)) {
                            CalcHitColor(segment, b, a, c, colorB, colorA, colorC);
                            hit = 1;
                        }
                    }
                    flip = 1 - flip;
                    count--;
                }
                data++;
                strip++;
                left--;
            } else {
                data += buffer.strips[strip].count * 2 + 3;
                strip++;
                left--;
            }
        }
    }
    return hit;
}

int VIRaster::PickPrimBufferPackVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIColorBuffer &colorBuffer, VIMaterialPal &pal)
{
    VIVect3 a, b, c;
    VIColor32 colorA, colorB, colorC;
    int hit = 0;
    int m, strip, left, count, flip, material, n;
    VIQWord *data, *colors;
    VIColor32 *color;
    VIPrimBuffer::VertexPackVUNC *from;

    data = buffer.data;
    colors = colorBuffer.data;
    strip = 0;
    for (m = 0; m < buffer.numMaterials; m++) {
        material = buffer.materials[m].material;
        left = buffer.materials[m].strips;
        material = pal.materials[material];
        while (left) {
            if (!Cull(segment, buffer.strips[strip].box)) {
                data += 2;
                flip = 0;
                n = 0;
                color = (VIColor32 *)colors;
                color += 2;
                Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->at, buffer.scaleAt, b);
                colorB.Unpack(*color);
                color++;
                data += 2;
                Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->at, buffer.scaleAt, c);
                colorC.Unpack(*color);
                color++;
                data += 2;
                colors++;
                count = buffer.strips[strip].count;
                count -= 2;
                from = (VIPrimBuffer::VertexPackVUNC *)data;
                while (count) {
                    a = b;
                    b = c;
                    colorA = colorB;
                    colorB = colorC;
                    Unpack(from->at, buffer.scaleAt, c);
                    colorC.Unpack(*color);
                    from++;
                    data += 2;
                    color++;
                    n++;
                    if (n == 4) {
                        colors++;
                        n = 0;
                    }
                    if (!flip) {
                        if (Pick(segment, material, a, b, c)) {
                            CalcHitColor(segment, a, b, c, colorA, colorB, colorC);
                            hit = 1;
                        }
                    } else {
                        if (Pick(segment, material, b, a, c)) {
                            CalcHitColor(segment, b, a, c, colorB, colorA, colorC);
                            hit = 1;
                        }
                    }
                    flip = 1 - flip;
                    count--;
                }

                n += 2;
                if (n > 4) {
                    n -= 4;
                    colors++;
                }
                if (n != 0) {
                    colors++;
                    n = 0;
                }
                data++;
                strip++;
                left--;
            } else {
                data += buffer.strips[strip].count * 2 + 3;
                if ((buffer.strips[strip].count + 4) % 4 == 0)
                    colors += (buffer.strips[strip].count + 4) / 4;
                else
                    colors += (buffer.strips[strip].count + 4) / 4 + 1;
                strip++;
                left--;
            }
        }
    }
    return hit;
}

int VIRaster::PickPrimBufferPackVUNCG(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal)
{
    VIVect3 a, b, c;
    VIColor32 colorA, colorB, colorC;
    int hit = 0;
    int m, strip, left, count, flip, material;
    VIQWord *data;

    data = buffer.data;
    strip = 0;
    for (m = 0; m < buffer.numMaterials; m++) {
        material = buffer.materials[m].material;
        left = buffer.materials[m].strips;
        material = pal.materials[material];
        while (left) {
            if (!Cull(segment, buffer.strips[strip].box)) {
                data += 2;
                flip = 0;
                Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->at, buffer.scaleAt, b);
                b += translations[((VIPrimBuffer::VertexPackVUNC *)data)->group];
                colorB.Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->color);
                data += 2;
                Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->at, buffer.scaleAt, c);
                c += translations[((VIPrimBuffer::VertexPackVUNC *)data)->group];
                colorC.Unpack(((VIPrimBuffer::VertexPackVUNC *)data)->color);
                data += 2;
                count = buffer.strips[strip].count;
                count -= 2;
                VIPrimBuffer::VertexPackVUNC *from = (VIPrimBuffer::VertexPackVUNC *)data;
                while (count) {
                    a = b;
                    b = c;
                    colorA = colorB;
                    colorB = colorC;
                    Unpack(from->at, buffer.scaleAt, c);
                    c += translations[from->group];
                    colorC.Unpack(from->color);
                    from++;
                    data += 2;
                    if (!flip) {
                        if (Pick(segment, material, a, b, c)) {
                            CalcHitColor(segment, a, b, c, colorA, colorB, colorC);
                            hit = 1;
                        }
                    } else {
                        if (Pick(segment, material, b, a, c)) {
                            CalcHitColor(segment, b, a, c, colorB, colorA, colorC);
                            hit = 1;
                        }
                    }
                    flip = 1 - flip;
                    count--;
                }
                data++;
                strip++;
                left--;
            } else {
                data += buffer.strips[strip].count * 2 + 3;
                strip++;
                left--;
            }
        }
    }
    return hit;
}
