// VIQueryTriList: Reset. The class is partial.
#include "vimath.h"

class VIBBox;

class VIQueryTriList {
public:
    int Reset(const VIBBox &box, const VIVect3 &newDirection, float angle);
    int Volume(const VIBBox &box);

    int count;                  // 0x00
    char pad4[28 - 4];
    VIVect3 direction;          // 0x1C
    float minimum;              // 0x28: the cosine of the largest angle
};

int VIQueryTriList::Reset(const VIBBox &box, const VIVect3 &newDirection, float angle)
{
    count = 0;
    if (Volume(box) < 0)
        return -1;
    direction = newDirection;
    minimum = cosf(angle * (3.1415926f / 180.0f));
    return 0;
}
