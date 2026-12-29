// VIHSpriteAnim: GetNodeFrame and SetNodeFrame. The classes are partial.
#include "vimath.h"

struct VIPackedQuat {
    short x, y, z, w;
    VIPackedQuat &operator=(const VIPackedQuat &q) { x = q.x; y = q.y; z = q.z; w = q.w; return *this; }
};

struct VIFrameRotation { float x, y, z, w; };

struct VIHSpriteFrame {
    VIFrameRotation rotation;   // 0x00
    float scale;                // 0x10
    VIVect3 location;           // 0x14
};

struct VIHSpritePackFrame {
    VIPackedQuat rotation;      // 0x00
    VIPackedQuat location;      // 0x08
};

struct VIAnimNode {
    int frames;
    int first;
};

class VIHSpriteAnim {
public:
    int GetNodeFrame(int node, int frame, VIHSpriteFrame &value);
    int SetNodeFrame(int node, int frame, VIHSpriteFrame &value);
    int SetNodeFrame(int node, int frame, VIHSpritePackFrame &value);

    char pad0[8];
    int format;                 // 0x08
    char padC[0x24 - 0x0C];
    VIAnimNode *nodes;          // 0x24
    void *frames;               // 0x28
};

int VIHSpriteAnim::SetNodeFrame(int node, int frame, VIHSpriteFrame &value)
{
    VIHSpriteFrame *all = (VIHSpriteFrame *)frames;
    if (format != 0)
        return -1;
    frame += nodes[node].first;
    all[frame] = value;
    return 0;
}

int VIHSpriteAnim::SetNodeFrame(int node, int frame, VIHSpritePackFrame &value)
{
    VIHSpritePackFrame *all = (VIHSpritePackFrame *)frames;
    if (format != 1)
        return -1;
    frame += nodes[node].first;
    all[frame] = value;
    return 0;
}

inline void Unpack(const VIPackedQuat &from, VIFrameRotation &to, float step)
{
    to.x = from.x * step;
    to.y = from.y * step;
    to.z = from.z * step;
    to.w = from.w * step;
}

int VIHSpriteAnim::GetNodeFrame(int node, int frame, VIHSpriteFrame &value)
{
    frame += nodes[node].first;
    switch (format) {
    case 0: {
        value = ((VIHSpriteFrame *)frames)[frame];
        break;
    }
    case 1: {
        VIHSpritePackFrame &packed = ((VIHSpritePackFrame *)frames)[frame];
        Unpack(packed.rotation, value.rotation, 1.0f / 32767.0f);
        Unpack(packed.location, (VIFrameRotation &)value.scale, 1.0f / 512.0f);
        break;
    }
    default:
        return -1;
    }
    return 0;
}
