// The emitters of VIParticleSystem, by priority: VIMultiMap<float, VIEmitterEntry>.
#include "vimap.h"

class VIMatrix44 {
public:
    VIMatrix44(const VIMatrix44 &other);
    ~VIMatrix44();
    float m[4][4];
} __attribute__((aligned(16)));

struct VIEmitterEntry {
    int unknown0, unknown4;
    VIMatrix44 transform;
};

template int VIMultiMap<float, VIEmitterEntry>::Insert(const float &, const VIEmitterEntry &);
template int VIMultiMap<float, VIEmitterEntry>::EraseFixup(int);
template int VIMultiMap<float, VIEmitterEntry>::Size() const;
template int VIMultiMap<float, VIEmitterEntry>::Erase(int);
template int VIMultiMap<float, VIEmitterEntry>::AddNode(int, int);
template int VIMultiMap<float, VIEmitterEntry>::LeftRotate(int);
template int VIMultiMap<float, VIEmitterEntry>::RightRotate(int);
template int VIMultiMap<float, VIEmitterEntry>::Allocate();
template int VIMultiMap<float, VIEmitterEntry>::LinkFreeChain(int);
template int VIMultiMap<float, VIEmitterEntry>::FreeNode(int);
#ifdef NONMATCHING
// 92/100: retail copies the pool's address for the loops of the expanded Next().
template int VIMultiMap<float, VIEmitterEntry>::Begin() const;
template int VIMultiMap<float, VIEmitterEntry>::Next(int) const;
template int VIMultiMap<float, VIEmitterEntry>::DestroyPool();
#endif
