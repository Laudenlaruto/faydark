// VIEnvRay: a ray from one point to another, and where it hit. The class is partial.
#include "vimath.h"

class VIEnvRay {
public:
    int Init(const VIVect3 &from, const VIVect3 &to, unsigned int newFlags);
    VIVect3 GetHitPoint() const;

    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    VIVect3 direction;          // 0x18
    float length;               // 0x24
    float invLength;            // 0x28
    unsigned int flags;         // 0x2C
    int f30;                    // 0x30
    int f34;                    // 0x34
    float hit;                  // 0x38
};

#ifdef NONMATCHING
// 57/58: one branch goes one instruction further.
int VIEnvRay::Init(const VIVect3 &from, const VIVect3 &to, unsigned int newFlags)
{
    start = from;
    end = to;
    direction = end;
    direction -= start;
    length = direction.NormalizeMagn();
    if (length != 0.0f)
        invLength = 1.0f / length;
    flags = newFlags;
    f30 = 0;
    f34 = 1;
    hit = 1.0f;
    return 0;
}
#endif

VIVect3 VIEnvRay::GetHitPoint() const
{
    VIVect3 to = end - start;
    return VIVect3(to.x * hit + start.x, to.y * hit + start.y, to.z * hit + start.z);
}
