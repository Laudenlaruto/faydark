// srs/VIPrimBuffer.

struct VIPrimMaterial {
    int unknown0;
    int unknown4;
    int start;
    int count;
};

class VIPrimBuffer {
public:
    int EndMaterial();
    char unknown0[0x40];
    int material;
    char unknown44[0x50 - 0x44];
    int vertexCount;
    int unknown54;
    VIPrimMaterial *materials;
};

int VIPrimBuffer::EndMaterial()
{
    materials[material].count = vertexCount - materials[material].start;
    material++;
    return 0;
}
