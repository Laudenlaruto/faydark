// VIMaterial: what the graphics chip gets for a layer. The classes are partial.
#include "vimath.h"

struct VIColor32 {
    unsigned char r, g, b, a;
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F &operator=(const VIColor32 &c)
    {
        r = c.r * (1.0f / 255.0f);
        g = c.g * (1.0f / 255.0f);
        b = c.b * (1.0f / 255.0f);
        a = c.a * (1.0f / 255.0f);
        return *this;
    }
    VIColor32F &operator*=(float s) { r *= s; g *= s; b *= s; a *= s; return *this; }
    float &operator[](int i) { return (&r)[i]; }
};

// Sixteen bytes of what goes to the graphics chip.
union VIQWord {
    int i[4];
    float f[4];
    unsigned long l[2];
};

struct VIZBuffer {              // the register ZBUF
    unsigned long base : 9;
    unsigned long pad9 : 15;
    unsigned long format : 4;
    unsigned long pad28 : 4;
    unsigned long mask : 1;
    unsigned long pad33 : 31;
};

struct VIMaterialLayer {
    int texture;                // 0x00: -1 for none
    int flags;                  // 0x04
    VIColor32 color;            // 0x08
    int blendMode;              // 0x0C
    VIMatrix33 matrix;          // 0x10
    float lodBias;              // 0x34
    VIVect2 uvRate;             // 0x38
    VIVect2 uvOffset;           // 0x40
    int f48;
    int f4C;
    unsigned long texturePacket[8]; // 0x50
};

class VIRaster {
public:
    long GetZBufferReg() const;

    char pad0[0x448C];
    int fog;                    // 0x448C
};

class VIMaterial {
public:
    int ConstructTextPass(int pass, VIRaster &raster, VIQWord *to);

    int unknown0[2];
    int layerCount;             // 0x08
    int flags;                  // 0x0C: 1 for the test of the depth, 2 for writing it
    int unknown10[8];
    VIMaterialLayer layers[3];  // 0x30
};

#define TAG(loops, end, pre, prim, format, registers) \
    ((unsigned long)(loops) | (unsigned long)(end) << 15 | (unsigned long)(pre) << 46 | (unsigned long)(prim) << 47 | \
     (unsigned long)(format) << 58 | (unsigned long)(registers) << 60)

int VIMaterial::ConstructTextPass(int pass, VIRaster &raster, VIQWord *to)
{
    VIColor32F color;
    if (layers[pass].flags & 6)
        to->i[0] = 3;
    else
        to->i[0] = 1;
    to->i[1] = 0;
    to->i[2] = 0;
    to->i[3] = 0;
    to++;
    to->l[0] = 0x1000000000008008;
    to->l[1] = 14;
    to++;
    if (layers[pass].blendMode)
        to->l[0] = flags & 1 ? 0x53001 : 0x33001;
    else
        to->l[0] = flags & 1 ? 0x5080B : 0x3080B;
    to->l[1] = 0x47;
    to++;
    switch (layers[pass].blendMode) {
    case 1:
        to->l[0] = 0x8000000048;
        to->l[1] = 0x42;
        break;
    case 2:
        to->l[0] = 0x8000000042;
        to->l[1] = 0x42;
        break;
    case 3:
        to->l[0] = 0x8000000044;
        to->l[1] = 0x42;
        break;
    case 4:
        to->l[0] = 0x8000000089;
        to->l[1] = 0x42;
        break;
    case 0:
    default:
        to->l[0] = 0x8000000064;
        to->l[1] = 0x42;
        break;
    }
    to++;
    if (layers[pass].flags & 4)
        to->l[0] = ((long)layers[pass].flags >> 1 & 1) | 4;
    else
        to->l[0] = (long)layers[pass].flags >> 1 & 1;
    to->l[1] = 8;
    to++;
    to->l[0] = layers[pass].texturePacket[0];
    to->l[1] = layers[pass].texturePacket[1];
    to++;
    to->l[0] = layers[pass].texturePacket[2];
    to->l[1] = layers[pass].texturePacket[3];
    to++;
    to->l[0] = layers[pass].texturePacket[4];
    to->l[1] = layers[pass].texturePacket[5];
    to++;
    to->l[0] = layers[pass].texturePacket[6];
    to->l[1] = layers[pass].texturePacket[7];
    to++;
    VIZBuffer z;
    *(long *)&z = raster.GetZBufferReg();
    to->l[0] = (unsigned long)z.base | (unsigned long)z.format << 24 | (unsigned long)(flags & 2 ? 0 : 1) << 32;
    to->l[1] = 0x4E;
    to++;
    int fog = raster.fog && layers[pass].blendMode != 4;
    int blended = layers[pass].blendMode != 0;
    to->l[0] = TAG(3, 1, 1, 0x1C | fog << 5 | blended << 6, 0, 3);
    to->l[1] = 0x412;
    to++;
    to->l[0] = TAG(3, 1, 1, 0x1D | fog << 5 | blended << 6, 0, 3);
    to->l[1] = 0x412;
    to++;
    to->l[0] = TAG(3, 1, 1, 0x0A | fog << 5 | blended << 6, 0, 2);
    to->l[1] = 0x41;
    to++;
    color = layers[pass].color;
    color *= 128.0f;
    if (layers[pass].blendMode)
        color[3] *= 0.5f;
    to->f[0] = color.r;
    to->f[1] = color.g;
    to->f[2] = color.b;
    to->f[3] = color.a;
    to++;
    to->f[0] = layers[pass].matrix.row[0].x;
    to->f[1] = layers[pass].matrix.row[0].y;
    to->f[2] = layers[pass].matrix.row[0].z;
    to++;
    to->f[0] = layers[pass].matrix.row[1].x;
    to->f[1] = layers[pass].matrix.row[1].y;
    to->f[2] = layers[pass].matrix.row[1].z;
    to++;
    to->f[0] = layers[pass].matrix.row[2].x + layers[pass].uvOffset.x;
    to->f[1] = layers[pass].matrix.row[2].y + layers[pass].uvOffset.y;
    to->f[2] = layers[pass].matrix.row[2].z;
    return 0;
}
