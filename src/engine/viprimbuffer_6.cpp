// srs/VIPrimBuffer.

struct VIPrim {
    int count;
    int unknown4[6];
};

class VIPrimBuffer {
public:
    int GetNumTriangles() const;
    int f0;
    int f4;
    int type;
    char unknownC[0x48 - 0xC];
    int numPrims;
    char unknown4C[0x5C - 0x4C];
    VIPrim *prims;
};

int VIPrimBuffer::GetNumTriangles() const
{
    int total = 0;
    if (type)
        return -1;
    for (int i = 0; i < numPrims; i++)
        total += prims[i].count - 2;
    return total;
}
