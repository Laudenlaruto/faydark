// The emitters of VIParticleSystem, by priority: VIMultiMap<float, VIEmitterEntry>.
#include "vimap.h"

class VIMatrix44 {
public:
    VIMatrix44(const VIMatrix44 &other);
    float m[4][4];
} __attribute__((aligned(16)));

struct VIEmitterEntry {
    int unknown0, unknown4;
    VIMatrix44 transform;
};

#ifdef NONMATCHING
// 195/199: retail copies the key for a second comparison (greater or equal), but does the same in both cases.
template int VIMultiMap<float, VIEmitterEntry>::Insert(const float &, const VIEmitterEntry &);
#endif
template int VIMultiMap<float, VIEmitterEntry>::EraseFixup(int);
template int VIMultiMap<float, VIEmitterEntry>::Size() const;
