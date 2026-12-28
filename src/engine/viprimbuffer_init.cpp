// VIPrimBuffer: Init and GetNumVertices. The class is partial.

class VIRaster;
enum VIPrimBufferType {};

class VIPrimBuffer {
public:
    struct Strip {
        int count;              // 0x00
        int unknown4[6];
    };

    int Init(VIRaster &raster, VIPrimBufferType newType, int newVertices, int newStrips, int newMaterials);
    int GetNumVertices() const;
    int CalcDataSize(int vertices, int strips, int materials);
    int Allocate();

    char pad0[8];
    int type;                   // 0x08
    char padC[68 - 12];
    int verticesMax;            // 0x44
    int strips;                 // 0x48
    int stripsMax;              // 0x4C
    char pad50[88 - 80];
    char *vertexData;           // 0x58
    Strip *stripData;           // 0x5C
    char *materialData;         // 0x60
    int f64;
    int data;                   // 0x68
};

int VIPrimBuffer::Init(VIRaster &raster, VIPrimBufferType newType, int newVertices, int newStrips, int newMaterials)
{
    type = newType;
    verticesMax = newVertices;
    stripsMax = newStrips;
    if (CalcDataSize(newVertices, newStrips, newMaterials) < 0 || Allocate() < 0)
        return -1;
    vertexData = (char *)(data + (int)vertexData);
    stripData = (Strip *)(data + (int)stripData);
    materialData = (char *)(data + (int)materialData);
    return 0;
}

int VIPrimBuffer::GetNumVertices() const
{
    int count = 0;
    switch (type) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 8:
        for (int i = 0; i < strips; i++)
            count += stripData[i].count;
        break;
    default:
        return -1;
    }
    return count;
}
