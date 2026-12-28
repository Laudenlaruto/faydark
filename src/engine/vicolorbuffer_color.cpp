// VIColorBuffer: adding a vertex colour to the packet that is being built beside a VIPrimBuffer. The classes are partial.

struct VIColor32 {
    unsigned char r, g, b, a;
};

struct _sceDmaTag {
    unsigned short qwc;
    unsigned char mark;
    unsigned char id;
    _sceDmaTag *next;
    unsigned int p[2];
};

// libdma.h: a tag that sends the data at an address, and one that ends a called list.
static inline void sceDmaAddRef(_sceDmaTag **tag, int count, void *addr)
{
    (*tag)->id = 0x30;
    (*tag)->next = (_sceDmaTag *)addr;
    (*tag)->qwc = count;
    (*tag)++;
}

static inline void sceDmaAddRet(_sceDmaTag **tag, int count)
{
    (*tag)->id = 0x60;
    (*tag)->next = 0;
    (*tag)->qwc = count;
    (*tag)++;
}

union VIQWord {
    unsigned int w[4];
    float f[4];
};

class VIRaster {
public:
    static int RStrip2Offset;
};

class VIPrimBuffer {
public:
    struct Material {
        int material;           // 0x00
        int count;              // 0x04
        int start;
        int unknownC;
    };

    struct Strip {
        int count;              // 0x00
        int unknown4[6];
    };

    char pad0[8];
    int type;                   // 0x08
    char padC[0x40 - 0xC];
    int numMaterials;           // 0x40
    char pad44[0x58 - 0x44];
    Material *materials;        // 0x58
    Strip *strips;              // 0x5C
    _sceDmaTag *vertices;       // 0x60
};

class VIColorBuffer {
public:
    struct Material {
        int material;           // 0x00
        int start;              // 0x04: its first tag
    };

    int Color(VIColor32 &c);
    void Put(unsigned int word);

    static VIPrimBuffer *pBuildSource;
    static _sceDmaTag *pBuildDMATag;
    static int BuildVQSource;
    static int BuildI;
    static int BuildM;
    static int BuildMLeft;
    static int BuildPLeft;
    static int BuildP;

    char pad0[0x10];
    int numMaterials;           // 0x10
    int numTags;                // 0x14
    int pad18;
    int numQWords;              // 0x1C
    int pad20;
    Material *materials;        // 0x24
    int pad28;
    VIQWord *data;                  // 0x2C
};

#define PUT(word)                               \
    data[numQWords].w[BuildI] = (word);         \
    BuildI++;                                   \
    if (BuildI == 4) {                          \
        BuildI = 0;                             \
        numQWords++;                            \
    }

int VIColorBuffer::Color(VIColor32 &c)
{
    if (BuildMLeft == 0) {
        if (numMaterials == pBuildSource->numMaterials)
            return -1;
        BuildM++;
        BuildMLeft = pBuildSource->materials[BuildM].count;
        materials[numMaterials].material = pBuildSource->materials[BuildM].material;
        materials[numMaterials].start = numTags;
    }
    if (BuildPLeft == 0) {
        BuildP++;
        BuildPLeft = pBuildSource->strips[BuildP].count;
        switch (pBuildSource->type) {
        case 2:
            sceDmaAddRef(&pBuildDMATag, BuildPLeft * 2 + 2, &pBuildSource->vertices[BuildVQSource]);
            BuildVQSource += 2;
            numTags++;
            if ((BuildPLeft + 4) % 4 == 0)
                sceDmaAddRef(&pBuildDMATag, (BuildPLeft + 4) / 4, &data[numQWords]);
            else
                sceDmaAddRef(&pBuildDMATag, (BuildPLeft + 4) / 4 + 1, &data[numQWords]);
            numTags++;
            PUT(0x01000104)
            PUT((pBuildSource->strips[BuildP].count << 16) | 0x6E008004)
            break;
        default:
            return -1;
        }
    }
    VIColor32 *to = (VIColor32 *)&data[numQWords].w[BuildI];
    to->r = c.r >> 1;
    to->g = c.g >> 1;
    to->b = c.b >> 1;
    to->a = c.a >> 1;
    BuildI++;
    if (BuildI == 4) {
        BuildI = 0;
        numQWords++;
    }
    switch (pBuildSource->type) {
    case 2:
        BuildVQSource += 2;
        BuildPLeft--;
        if (BuildPLeft == 0) {
            BuildMLeft--;
            PUT(VIRaster::RStrip2Offset | 0x14000000)
            PUT(0x01000404)
            while (BuildI != 0) {
                PUT(0)
            }
            BuildVQSource++;
        }
        if (BuildMLeft == 0) {
            sceDmaAddRet(&pBuildDMATag, 0);
            numTags++;
            numMaterials++;
        }
        break;
    default:
        return -1;
    }
    return 0;
}
