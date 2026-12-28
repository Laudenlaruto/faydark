// VICollide: a query against one of its buffers, and what they take. The class is partial.
#include "vicontainers.h"
#include "vimath.h"

extern "C" int printf(const char *format, ...);

class VIQueryTriList;

class VICollBuffer {
public:
    int unknown0[13];
    int primCount;              // 0x34
    int unknown38[7];
    int dataSize;               // 0x54
    int f58;
};

class VICollide {
public:
    int Query(const VIBBox &box, const VIBBox &local, VIQueryTriList &list, VICollBuffer &buffer);
    int QueryObj(const VIBBox &box, VIQueryTriList &list, int index);
    int DebugResources();

    int unknown0[4];
    VIMatrix44 toWorld;         // 0x010
    VIMatrix44 toObject;        // 0x050
    VIVect3 vertices[32];       // 0x090
    VIPool<VICollBuffer *> buffers; // 0x210
};

int VICollide::QueryObj(const VIBBox &box, VIQueryTriList &list, int index)
{
    VIBBox local;
    local.min.Set(0.0f, 0.0f, 0.0f);
    local.max.Set(0.0f, 0.0f, 0.0f);
    VICollBuffer *buffer = buffers[index];
    box.Transform(toObject, local);
    return Query(box, local, list, *buffer);
}

int VICollide::DebugResources()
{
    int size = 0;
    int prims = 0;
    for (int i = buffers.Begin(); i != buffers.End(); i = buffers.Next(i)) {
        VICollBuffer *buffer = buffers[i];
        size += buffer->dataSize + sizeof(VICollBuffer);
        prims += buffer->primCount;
    }
    printf("CollBuffers: %d\n", buffers.Size());
    printf("CollBuffers Prims: %d\n", prims);
    printf("CollBuffers Size: %d\n", size);
    return size;
}
