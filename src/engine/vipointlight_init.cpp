// VIPointLight: Init. The class is partial.
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;
};

class VIPointLight {
public:
    int Init(float radius, const VIColor32F &newColor);

    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    int unknown30[4];
    VIColor32F color;           // 0x40
};

int VIPointLight::Init(float radius, const VIColor32F &newColor)
{
    sphere.r = radius;
    const VISphere &s = sphere;
    VIVect3 &min = bounds.min;
    min = s.c;
    {
        float r = s.r;
        min.x -= r;
        min.y -= r;
        min.z -= r;
    }
    VIVect3 &max = bounds.max;
    max = s.c;
    {
        float r = s.r;
        max.x += r;
        max.y += r;
        max.z += r;
    }
    color = newColor;
    return 0;
}
