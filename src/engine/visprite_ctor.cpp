// VISprite: the constructor. The classes are partial.
#include "vimath.h"
#include "vidictionary.h"

struct VIBox {
    VIBox() { low.Set(0, 0, 0); high.Set(0, 0, 0); }

    VIVect3 low, high;
};

class VISprite : public VIResource {
public:
    VISprite();

    VIBox box;                  // 0x08
    VIVect4 sphere;             // 0x20
    float lodOffDistance;       // 0x30
    int f34;                    // 0x34
    int f38;                    // 0x38
    virtual ~VISprite();
};

VISprite::VISprite()
{
    f38 = -1;
    f34 = 0;
    lodOffDistance = 500.0f;
}
