// srs/VIPrimBuffer.

struct VIPrimMaterial {
    int material;
    int count;
    int start;
    int fC;
};

class VIPrimBuffer {
public:
    int BeginMaterial(int material);
    char unknown0[0x40];
    int numMaterials;
    char unknown44[0x50 - 0x44];
    int numVertices;
    int f54;
    VIPrimMaterial *materials;
};

int VIPrimBuffer::BeginMaterial(int material)
{
    materials[numMaterials].material = material;
    materials[numMaterials].start = numVertices;
    materials[numMaterials].fC = 0;
    materials[numMaterials].count = 0;
    return 0;
}
