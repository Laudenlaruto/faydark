// VIPrimBuffer: destructor and the per-vertex attribute setters.
#include "vimath.h"

struct VIVect2S16 {
    unsigned short x, y;
    VIVect2S16 &operator=(const VIVect2S16 &v) { x = v.x; y = v.y; return *this; }
};
struct VIVect3S8 {
    unsigned char x, y, z;
    VIVect3S8 &operator=(const VIVect3S8 &v) { x = v.x; y = v.y; z = v.z; return *this; }
};
struct VIColor32 { unsigned char r, g, b, a; };
struct VIVect4U8 {
    unsigned char x, y, z, w;
    VIVect4U8 &operator=(const VIVect4U8 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
};
struct VIVect4S8 {
    unsigned char x, y, z, w;
    VIVect4S8 &operator=(const VIVect4S8 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
};

class VIPrimBuffer {
public:
    // The pending vertex. Unsized arrays: retail does not address these through gp.
    static VIVect2 PrimUV0[];
    static VIVect2S16 PrimUV0S16[];
    static VIVect2 PrimUV1[];
    static VIVect2S16 PrimUV1S16[];
    static VIVect3 PrimNormal[];
    static VIVect3S8 PrimNormalS8[];
    static VIColor32 PrimColor[];
    static VIVect4U8 PrimBones[];
    static VIVect4S8 PrimWeightsS8[];
    static short PrimVertexGroup[];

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
    PrimUV0[0] = uv;
    return 0;
}

int VIPrimBuffer::UV0(VIVect2S16 &uv)
{
    PrimUV0S16[0] = uv;
    return 0;
}

int VIPrimBuffer::UV1(VIVect2 &uv)
{
    PrimUV1[0] = uv;
    return 0;
}

int VIPrimBuffer::UV1(VIVect2S16 &uv)
{
    PrimUV1S16[0] = uv;
    return 0;
}

int VIPrimBuffer::Normal(VIVect3 &n)
{
    PrimNormal[0] = n;
    return 0;
}

int VIPrimBuffer::Normal(VIVect3S8 &n)
{
    PrimNormalS8[0] = n;
    return 0;
}

int VIPrimBuffer::Color(VIColor32 &c)
{
    PrimColor[0] = c;
    return 0;
}

int VIPrimBuffer::Bones(VIVect4U8 &bones)
{
    PrimBones[0] = bones;
    return 0;
}

int VIPrimBuffer::Weights(VIVect4S8 &weights)
{
    PrimWeightsS8[0] = weights;
    return 0;
}

int VIPrimBuffer::VertexGroup(short group)
{
    PrimVertexGroup[0] = group;
    return 0;
}
