// VIPrimBuffer: destructor and the per-vertex attribute setters.
#include "vimath.h"

struct VIVect2S16 {
    unsigned short x, y;
    VIVect2S16() { x = 0; y = 0; }
    VIVect2S16 &operator=(const VIVect2S16 &v) { x = v.x; y = v.y; return *this; }
};
struct VIVect3S8 {
    unsigned char x, y, z;
    VIVect3S8() { x = 0; y = 0; z = 0; }
    VIVect3S8 &operator=(const VIVect3S8 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};
struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
};
struct VIVect4U8 {
    unsigned char x, y, z, w;
    VIVect4U8() { x = 0; y = 0; z = 0; w = 0; }
    VIVect4U8 &operator=(const VIVect4U8 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
};
struct VIVect4S8 {
    unsigned char x, y, z, w;
    VIVect4S8() { x = 0; y = 0; z = 0; w = 0; }
    VIVect4S8 &operator=(const VIVect4S8 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
};

class VIPrimBuffer {
public:
    // The pending vertex.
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
    static short PrimVertexGroup;

    ~VIPrimBuffer();
    void Clear();
    int Lock();
    int UV0(VIVect2 &uv);
    int UV0(VIVect2S16 &uv);
    int UV1(VIVect2 &uv);
    int UV1(VIVect2S16 &uv);
    int Normal(VIVect3 &n);
    int Normal(VIVect3S8 &n);
    int Color(VIColor32 &c);
    int Bones(VIVect4U8 &bones);
    int Weights(VIVect4S8 &weights);
    int VertexGroup(short group);

    int unknown0[3];
    int locked;                 // 0x0C
};

VIVect2 VIPrimBuffer::PrimUV0;
VIVect2S16 VIPrimBuffer::PrimUV0S16;
VIVect2 VIPrimBuffer::PrimUV1;
VIVect2S16 VIPrimBuffer::PrimUV1S16;
VIVect3 VIPrimBuffer::PrimNormal;
VIVect3S8 VIPrimBuffer::PrimNormalS8;
VIColor32 VIPrimBuffer::PrimColor;
VIVect4U8 VIPrimBuffer::PrimBones;
VIVect4 VIPrimBuffer::PrimWeights;
VIVect4S8 VIPrimBuffer::PrimWeightsS8;

VIPrimBuffer::~VIPrimBuffer()
{
    Clear();
}

int VIPrimBuffer::Lock()
{
    if (locked)
        return -1;
    locked = 1;
    return 0;
}

int VIPrimBuffer::UV0(VIVect2 &uv)
{
    PrimUV0 = uv;
    return 0;
}

int VIPrimBuffer::UV0(VIVect2S16 &uv)
{
    PrimUV0S16 = uv;
    return 0;
}

int VIPrimBuffer::UV1(VIVect2 &uv)
{
    PrimUV1 = uv;
    return 0;
}

int VIPrimBuffer::UV1(VIVect2S16 &uv)
{
    PrimUV1S16 = uv;
    return 0;
}

int VIPrimBuffer::Normal(VIVect3 &n)
{
    PrimNormal = n;
    return 0;
}

int VIPrimBuffer::Normal(VIVect3S8 &n)
{
    PrimNormalS8 = n;
    return 0;
}

int VIPrimBuffer::Color(VIColor32 &c)
{
    PrimColor = c;
    return 0;
}

int VIPrimBuffer::Bones(VIVect4U8 &bones)
{
    PrimBones = bones;
    return 0;
}

int VIPrimBuffer::Weights(VIVect4S8 &weights)
{
    PrimWeightsS8 = weights;
    return 0;
}

int VIPrimBuffer::VertexGroup(short group)
{
    PrimVertexGroup = group;
    return 0;
}
