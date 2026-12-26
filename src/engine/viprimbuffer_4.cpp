// srs/VIPrimBuffer.

struct VIVect4 {
    float x, y, z, w;
};

class VIPrimBuffer {
public:
    int Weights(VIVect4 &weights);
    static VIVect4 PrimWeights;
};

int VIPrimBuffer::Weights(VIVect4 &weights)
{
    PrimWeights.x = weights.x;
    PrimWeights.y = weights.y;
    PrimWeights.z = weights.z;
    PrimWeights.w = weights.w;
    return 0;
}
