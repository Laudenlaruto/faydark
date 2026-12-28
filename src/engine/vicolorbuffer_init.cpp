// VIColorBuffer: its size, and the buffer it takes its colours to. The classes are partial.

struct VIColor32;

struct _sceDmaTag {
    int f0[4];
};

struct VIPrimStrip {
    int count;                  // 0x00
    int unknown4[6];
};

class VIPrimBuffer {
public:
    int unknown0[2];
    int type;                   // 0x08
    int unknownC[13];
    int vertexCount;            // 0x40
    int f44;
    int stripCount;             // 0x48
    int unknown4C[4];
    VIPrimStrip *strips;        // 0x5C
};

class VIRaster {
public:
    int SharePrimBuffer(int index);
    VIPrimBuffer *PrimBuffer(int index);
};

class VIColorBuffer {
public:
    int CalcDataSize(VIPrimBuffer &buffer);
    int Init(int newBuffer, VIRaster &raster);
    int Lock(VIRaster &raster);
    int Allocate();

    static VIPrimBuffer *pBuildSource;
    static _sceDmaTag *pBuildDMATag;
    static int BuildVQSource;
    static int BuildI;
    static int BuildM;
    static int BuildMLeft;
    static int BuildPLeft;
    static int BuildP;

    int unknown0[2];
    int locked;                 // 0x08
    int buffer;                 // 0x0C
    int f10;
    int current;                // 0x14
    int tagCount;               // 0x18
    int f1C;
    int blockCount;             // 0x20
    char *source;               // 0x24
    char *tags;                 // 0x28
    char *blocks;               // 0x2C
    int size;                   // 0x30
    char *data;                 // 0x34
};

// To the next 16 bytes.
static inline int Align16(int size)
{
    int rest = size & 15;
    return rest ? size - rest + 16 : size;
}

int VIColorBuffer::CalcDataSize(VIPrimBuffer &buffer)
{
    if (buffer.type != 2)
        return -1;
    size = 0;
    source = 0;
    size += buffer.vertexCount * 8;
    size = Align16(size);
    tags = (char *)size;
    tagCount = buffer.stripCount * 2 + buffer.vertexCount;
    size += tagCount * 16;
    size = Align16(size);
    blockCount = 0;
    for (int i = 0; i < buffer.stripCount; i++) {
        int count = buffer.strips[i].count + 4;
        if (count % 4 == 0)
            blockCount += count / 4;
        else
            blockCount += count / 4 + 1;
    }
    blocks = (char *)size;
    size += blockCount * 16;
    size = Align16(size);
    return 0;
}

int VIColorBuffer::Init(int newBuffer, VIRaster &raster)
{
    buffer = newBuffer;
    if (raster.SharePrimBuffer(newBuffer) < 0)
        return -1;
    if (CalcDataSize(*raster.PrimBuffer(newBuffer)) < 0)
        return -1;
    if (Allocate() < 0)
        return -1;
    source = data + (int)source;
    tags = data + (int)tags;
    blocks = data + (int)blocks;
    return 0;
}

int VIColorBuffer::Lock(VIRaster &raster)
{
    if (locked)
        return -1;
    locked = 1;
    pBuildSource = raster.PrimBuffer(buffer);
    pBuildDMATag = (_sceDmaTag *)tags + current;
    BuildVQSource = 0;
    BuildI = 0;
    BuildM = -1;
    BuildMLeft = 0;
    BuildP = -1;
    BuildPLeft = 0;
    return 0;
}
