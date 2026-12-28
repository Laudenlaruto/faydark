// VIPrimBuffer: writing a packed vertex and closing a strip of the display list. The classes are partial.

struct VIVect2S16 {
    unsigned short x, y;
    VIVect2S16();
    VIVect2S16 &operator=(const VIVect2S16 &v) { x = v.x; y = v.y; return *this; }
};
struct VIVect3S16 {
    short x, y, z;
    VIVect3S16();
    short &operator[](int i) { return (&x)[i]; }
    VIVect3S16 &operator=(const VIVect3S16 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};
struct VIVect3S8 {
    unsigned char x, y, z;
    VIVect3S8();
    VIVect3S8 &operator=(const VIVect3S8 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};
struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32();
};
struct VIVect4U8 {
    unsigned char x, y, z, w;
    VIVect4U8();
    unsigned char &operator[](int i) { return (&x)[i]; }
    VIVect4U8 &operator=(const VIVect4U8 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
};
struct VIVect4S8 {
    unsigned char x, y, z, w;
    VIVect4S8();
    VIVect4S8 &operator=(const VIVect4S8 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
};

union VIQWord {
    unsigned int w[4];
    float f[4];
};

class VIRaster {
public:
    static int RStripOffset;
    static int RStrip2Offset;
    static int RStrip3Offset;
    static int RStrip4Offset;
    static int RStrip6Offset;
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
        int unknown4[6];
    };

    // The vertices as they are sent: VIF unpack codes and the data they are for.
    struct VertexPackVUNC {
        unsigned int code;      // 0x00
        VIVect3S16 at;          // 0x04
        short oneAt;            // 0x0A: 1 in the position's scale, or the vertex group
        VIVect2S16 uv;          // 0x0C
        short oneUV;            // 0x10: 1 in the texture coordinates' scale
        short unknown12;
        unsigned int code2;     // 0x14
        VIVect3S8 normal;       // 0x18
        char unknown1B;
        VIColor32 color;        // 0x1C
    };

    struct VertexPackVUNBW {
        unsigned int code;      // 0x00
        VIVect3S16 at;          // 0x04
        VIVect2S16 uv;          // 0x0A
        short oneUV;            // 0x0E
        unsigned int code2;     // 0x10
        VIVect3S8 normal;       // 0x14
        char unknown17;
        VIVect4S8 weights;      // 0x18
        VIVect4U8 bones;        // 0x1C
    };

    struct VertexPackVU {
        unsigned int code;      // 0x00
        VIVect3S16 at;          // 0x04
        VIVect2S16 uv;          // 0x0A
        short oneUV;            // 0x0E
    };

    static VIVect2S16 PrimUV0S16;
    static VIVect3S8 PrimNormalS8;
    static VIColor32 PrimColor;
    static VIVect4U8 PrimBones;
    static VIVect4S8 PrimWeightsS8;
    static short PrimVertexGroup;
    static int PrimVQStart;

    int Vertex(VIVect3S16 &v);
    int End();

    char pad0[8];
    int type;                   // 0x08
    char padC[0x30 - 0xC];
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
    VIQWord *data;                  // 0x60
};

int VIPrimBuffer::Vertex(VIVect3S16 &v)
{
    switch (type) {
    case PRIMBUFFER_PACKVUNC: {
        VertexPackVUNC *p = (VertexPackVUNC *)&data[numQWords];
        p->code = (strips[numStrips].count * 4 + 1) | 0x6D028000;
        p->at.x = v[0];
        p->at.y = v[1];
        p->at.z = v[2];
        p->oneAt = (short)(1.0f / scaleAt);
        p->uv.x = PrimUV0S16.x;
        p->uv.y = PrimUV0S16.y;
        p->oneUV = (short)(1.0f / scaleUV);
        p->unknown12 = 0;
        p->code2 = (strips[numStrips].count * 4 + 3) | 0x6E028000;
        p->normal.x = PrimNormalS8.x;
        p->normal.y = PrimNormalS8.y;
        p->normal.z = PrimNormalS8.z;
        p->unknown1B = 0;
        VIColor32 *color = &p->color;
        color->r = PrimColor.r >> 1;
        color->g = PrimColor.g >> 1;
        color->b = PrimColor.b >> 1;
        color->a = PrimColor.a >> 1;
        strips[numStrips].count++;
        numQWords += 2;
        break;
    }
    case PRIMBUFFER_PACKVUNCG: {
        VertexPackVUNC *p = (VertexPackVUNC *)&data[numQWords];
        p->code = (strips[numStrips].count * 4 + 1) | 0x6D028000;
        p->at = v;
        p->oneAt = PrimVertexGroup;
        p->uv.x = PrimUV0S16.x;
        p->uv.y = PrimUV0S16.y;
        p->oneUV = (short)(1.0f / scaleUV);
        p->unknown12 = 0;
        p->code2 = (strips[numStrips].count * 4 + 3) | 0x6E028000;
        p->normal.x = PrimNormalS8.x;
        p->normal.y = PrimNormalS8.y;
        p->normal.z = PrimNormalS8.z;
        p->unknown1B = 0;
        VIColor32 *color = &p->color;
        color->r = PrimColor.r >> 1;
        color->g = PrimColor.g >> 1;
        color->b = PrimColor.b >> 1;
        color->a = PrimColor.a >> 1;
        strips[numStrips].count++;
        numQWords += 2;
        break;
    }
    case PRIMBUFFER_PACKVUNBW: {
        VertexPackVUNBW *p = (VertexPackVUNBW *)&data[numQWords];
        p->code = (strips[numStrips].count * 5 + 1) | 0x69028000;
        p->at = v;
        p->uv.x = PrimUV0S16.x;
        p->uv.y = PrimUV0S16.y;
        p->oneUV = (short)(1.0f / scaleUV);
        p->code2 = (strips[numStrips].count * 5 + 3) | 0x6E038000;
        p->normal.x = PrimNormalS8.x;
        p->normal.y = PrimNormalS8.y;
        p->normal.z = PrimNormalS8.z;
        p->unknown17 = 0;
        p->bones[0] = PrimBones[0] == 255 ? 0 : PrimBones[0];
        p->bones[1] = PrimBones[1] == 255 ? 0 : PrimBones[1];
        p->bones[2] = PrimBones[2] == 255 ? 0 : PrimBones[2];
        p->bones[3] = PrimBones[3] == 255 ? 0 : PrimBones[3];
        p->weights = PrimWeightsS8;
        strips[numStrips].count++;
        numQWords += 2;
        break;
    }
    case PRIMBUFFER_PACKVU: {
        VertexPackVU *p = (VertexPackVU *)&data[numQWords];
        p->code = (strips[numStrips].count * 2 + 1) | 0x69028000;
        p->at.x = v[0];
        p->at.y = v[1];
        p->at.z = v[2];
        p->uv.x = PrimUV0S16.x;
        p->uv.y = PrimUV0S16.y;
        p->oneUV = (short)(1.0f / scaleUV);
        strips[numStrips].count++;
        numQWords++;
        break;
    }
    default:
        return -1;
    }
    return 0;
}

int VIPrimBuffer::End()
{
    switch (type) {
    case PRIMBUFFER_VUNC:
        data[PrimVQStart].w[3] = ((strips[numStrips].count * 4 + 1) << 16) | 0x6C008000;
        data[PrimVQStart + 1].w[0] = strips[numStrips].count;
        data[PrimVQStart + 1].w[1] = 0;
        data[PrimVQStart + 1].w[2] = 0;
        data[PrimVQStart + 1].w[3] = 0;
        data[numQWords].w[0] = 0;
        data[numQWords].w[1] = 0;
        data[numQWords].w[2] = 0;
        data[numQWords].w[3] = VIRaster::RStripOffset | 0x14000000;
        numQWords++;
        materials[numMaterials].strips++;
        numStrips++;
        break;
    case PRIMBUFFER_PACKVUNC:
        data[PrimVQStart].w[3] = 0x6C018000;
        data[PrimVQStart + 1].w[0] = strips[numStrips].count;
        data[PrimVQStart + 1].w[1] = 0;
        data[PrimVQStart + 1].w[2] = 0;
        data[PrimVQStart + 1].w[3] = 0;
        data[numQWords].w[0] = 0;
        data[numQWords].w[1] = 0;
        data[numQWords].w[2] = 0;
        data[numQWords].w[3] = VIRaster::RStrip2Offset | 0x14000000;
        numQWords++;
        materials[numMaterials].strips++;
        numStrips++;
        break;
    case PRIMBUFFER_PACKVUNCG:
        data[PrimVQStart].w[3] = 0x6C018000;
        data[PrimVQStart + 1].w[0] = strips[numStrips].count;
        data[PrimVQStart + 1].w[1] = 0;
        data[PrimVQStart + 1].w[2] = 0;
        data[PrimVQStart + 1].w[3] = 0;
        data[numQWords].w[0] = 0;
        data[numQWords].w[1] = 0;
        data[numQWords].w[2] = 0;
        data[numQWords].w[3] = VIRaster::RStrip3Offset | 0x14000000;
        numQWords++;
        materials[numMaterials].strips++;
        numStrips++;
        break;
    case PRIMBUFFER_PACKVUNBW:
        data[PrimVQStart].w[3] = 0x6C018000;
        data[PrimVQStart + 1].w[0] = strips[numStrips].count;
        data[PrimVQStart + 1].w[1] = 0;
        data[PrimVQStart + 1].w[2] = 0;
        data[PrimVQStart + 1].w[3] = 0;
        data[numQWords].w[0] = 0;
        data[numQWords].w[1] = 0;
        data[numQWords].w[2] = 0;
        data[numQWords].w[3] = VIRaster::RStrip4Offset | 0x14000000;
        numQWords++;
        materials[numMaterials].strips++;
        numStrips++;
        break;
    case PRIMBUFFER_PACKVU:
        data[PrimVQStart].w[3] = 0x6C018000;
        data[PrimVQStart + 1].w[0] = strips[numStrips].count;
        data[PrimVQStart + 1].w[1] = 0;
        data[PrimVQStart + 1].w[2] = 0;
        data[PrimVQStart + 1].w[3] = 0;
        data[numQWords].w[0] = 0;
        data[numQWords].w[1] = 0;
        data[numQWords].w[2] = 0;
        data[numQWords].w[3] = VIRaster::RStrip6Offset | 0x14000000;
        numQWords++;
        materials[numMaterials].strips++;
        numStrips++;
        break;
    default:
        return -1;
    }
    return 0;
}
