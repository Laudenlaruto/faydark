// VIPrimBuffer: an empty one, how much it needs, beginning a strip, and the vertices that are not packed. The class is partial.

struct VIVect2 {
    float x, y;
    VIVect2();
    void Set(float ax, float ay) { x = ax; y = ay; }
};
struct VIVect3 {
    float x, y, z;
    VIVect3();
    float &operator[](int i) { return (&x)[i]; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct VIVect4 {
    float x, y, z, w;
    VIVect4();
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
};
struct VIVect2S16 {
    short x, y;
    VIVect2S16();
    void Set(short ax, short ay) { x = ax; y = ay; }
};
struct VIVect3S8 {
    signed char x, y, z;
    VIVect3S8();
    void Set(signed char ax, signed char ay, signed char az) { x = ax; y = ay; z = az; }
};
struct VIVect4S8 {
    signed char x, y, z, w;
    VIVect4S8();
    void Set(signed char ax, signed char ay, signed char az, signed char aw) { x = ax; y = ay; z = az; w = aw; }
};
struct VIVect4U8 {
    unsigned char x, y, z, w;
    VIVect4U8();
    void Set(unsigned char ax, unsigned char ay, unsigned char az, unsigned char aw) { x = ax; y = ay; z = az; w = aw; }
};
struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32();
    void Set(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa) { r = ar; g = ag; b = ab; a = aa; }
};
struct VIColor32F {
    float r, g, b, a;
    VIColor32F() { Set(0.0f, 0.0f, 0.0f, 0.0f); }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32F &operator=(const VIColor32 &c)
    {
        Set(c.r * (1.0f / 255.0f), c.g * (1.0f / 255.0f), c.b * (1.0f / 255.0f), c.a * (1.0f / 255.0f));
        return *this;
    }
};

union VIQWord {
    unsigned int w[4];
    float f[4];
};

#define VIALIGN(n, to) ((n) & ((to) - 1) ? (n) - ((n) & ((to) - 1)) + (to) : (n))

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
        int unknown0[4];
    };

    struct Strip {
        int count;              // 0x00
        int unknown4[6];
    };

    static VIVect2 PrimUV0;
    static VIVect2S16 PrimUV0S16;
    static VIVect2 PrimUV1;
    static VIVect2S16 PrimUV1S16;
    static VIVect3 PrimNormal;
    static VIVect3S8 PrimNormalS8;
    static VIColor32 PrimColor;
    static VIVect4U8 PrimBones;
    static VIVect4 PrimWeights;
    static VIVect4S8 PrimWeightsS8;
    static int PrimVQStart;

    int Clear();
    int Begin(int primitive);
    int Vertex(VIVect3 &at);
    int CalcDataSize(int newMaterials, int newStrips, int newVertices);

    int unknown0[2];
    int type;                   // 0x08
    int fC;                     // 0x0C
    int f10;                    // 0x10
    int unknown14[7];
    VIVect4 scale;              // 0x30: of the packed positions and texture coordinates
    int material;               // 0x40: the next of each
    int f44;                    // 0x44
    int strip;                  // 0x48
    int f4C;                    // 0x4C
    int qword;                  // 0x50
    int numQWordsNeeded;        // 0x54
    Material *materials;        // 0x58: these are offsets until the data is there
    Strip *strips;               // 0x5C
    VIQWord *data;                 // 0x60
    int size;                   // 0x64
    char *memory;               // 0x68
};

int VIPrimBuffer::Clear()
{
    if (memory)
        delete[] memory;
    type = 0;
    fC = 0;
    f10 = 0;
    scale.Set(0.0f, 0.0f, 0.0f, 0.0f);
    PrimVQStart = 0;
    PrimUV0.Set(0.0f, 0.0f);
    PrimUV0S16.Set(0, 0);
    PrimUV1.Set(0.0f, 0.0f);
    PrimUV1S16.Set(0, 0);
    PrimNormal.Set(0.0f, 0.0f, 0.0f);
    PrimNormalS8.Set(0, 0, 0);
    PrimColor.Set(255, 255, 255, 255);
    PrimBones.Set(255, 255, 255, 255);
    PrimWeights.Set(0.0f, 0.0f, 0.0f, 0.0f);
    PrimWeightsS8.Set(0, 0, 0, 0);
    material = 0;
    f44 = 0;
    strip = 0;
    f4C = 0;
    qword = 0;
    numQWordsNeeded = 0;
    materials = 0;
    strips = 0;
    data = 0;
    size = 0;
    memory = 0;
    return 0;
}

int VIPrimBuffer::Begin(int primitive)
{
    switch (type) {
    case PRIMBUFFER_VUNC:
        strips[strip].count = 0;
        PrimVQStart = qword;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        break;
    case PRIMBUFFER_PACKVUNC:
        strips[strip].count = 0;
        PrimVQStart = qword;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        break;
    case PRIMBUFFER_PACKVUNCG:
        strips[strip].count = 0;
        PrimVQStart = qword;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        break;
    case PRIMBUFFER_PACKVUNBW:
        strips[strip].count = 0;
        PrimVQStart = qword;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        break;
    case PRIMBUFFER_PACKVU:
        strips[strip].count = 0;
        PrimVQStart = qword;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        data[qword].w[0] = 0;
        data[qword].w[1] = 0;
        data[qword].w[2] = 0;
        data[qword].w[3] = 0;
        qword++;
        break;
    default:
        return -1;
    }
    return 0;
}

int VIPrimBuffer::Vertex(VIVect3 &at)
{
    switch (type) {
    case PRIMBUFFER_VUNC: {
        VIColor32F color;
        strips[strip].count++;
        data[qword].f[0] = at[0];
        data[qword].f[1] = at[1];
        data[qword].f[2] = at[2];
        data[qword].f[3] = 1.0f;
        qword++;
        data[qword].f[0] = PrimUV0.x;
        data[qword].f[1] = PrimUV0.y;
        data[qword].f[2] = 1.0f;
        data[qword].f[3] = 0.0f;
        qword++;
        data[qword].f[0] = PrimNormal.x;
        data[qword].f[1] = PrimNormal.y;
        data[qword].f[2] = PrimNormal.z;
        data[qword].f[3] = 0.0f;
        qword++;
        color = PrimColor;
        data[qword].f[0] = color.r;
        data[qword].f[1] = color.g;
        data[qword].f[2] = color.b;
        data[qword].f[3] = color.a;
        qword++;
        break;
    }
    default:
        return -1;
    }
    return 0;
}

int VIPrimBuffer::CalcDataSize(int newMaterials, int newStrips, int newVertices)
{
    switch (type) {
    case PRIMBUFFER_VUNC:
        materials = 0;
        size = newMaterials * sizeof(Material);
        strips = (Strip *)VIALIGN(size, 16);
        size = (int)strips + newStrips * sizeof(Strip);
        data = (VIQWord *)VIALIGN(size, 16);
        numQWordsNeeded = newStrips * 3 + newVertices * 4;
        size = (int)data + numQWordsNeeded * sizeof(VIQWord);
        size = VIALIGN(size, 16);
        break;
    case PRIMBUFFER_PACKVUNC:
        materials = 0;
        size = newMaterials * sizeof(Material);
        strips = (Strip *)VIALIGN(size, 16);
        size = (int)strips + newStrips * sizeof(Strip);
        data = (VIQWord *)VIALIGN(size, 16);
        numQWordsNeeded = newStrips * 3 + newVertices * 2;
        size = (int)data + numQWordsNeeded * sizeof(VIQWord);
        size = VIALIGN(size, 16);
        break;
    case PRIMBUFFER_PACKVUNCG:
        materials = 0;
        size = newMaterials * sizeof(Material);
        strips = (Strip *)VIALIGN(size, 16);
        size = (int)strips + newStrips * sizeof(Strip);
        data = (VIQWord *)VIALIGN(size, 16);
        numQWordsNeeded = newStrips * 3 + newVertices * 2;
        size = (int)data + numQWordsNeeded * sizeof(VIQWord);
        size = VIALIGN(size, 16);
        break;
    case PRIMBUFFER_PACKVUNBW:
        materials = 0;
        size = newMaterials * sizeof(Material);
        strips = (Strip *)VIALIGN(size, 16);
        size = (int)strips + newStrips * sizeof(Strip);
        data = (VIQWord *)VIALIGN(size, 16);
        numQWordsNeeded = newStrips * 3 + newVertices * 2;
        size = (int)data + numQWordsNeeded * sizeof(VIQWord);
        size = VIALIGN(size, 16);
        break;
    case PRIMBUFFER_PACKVU:
        materials = 0;
        size = newMaterials * sizeof(Material);
        strips = (Strip *)VIALIGN(size, 16);
        size = (int)strips + newStrips * sizeof(Strip);
        data = (VIQWord *)VIALIGN(size, 16);
        numQWordsNeeded = newStrips * 3 + newVertices;
        size = (int)data + numQWordsNeeded * sizeof(VIQWord);
        size = VIALIGN(size, 16);
        break;
    default:
        return -1;
    }
    return 0;
}
