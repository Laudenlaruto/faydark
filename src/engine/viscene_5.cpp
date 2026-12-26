// srs/VIScene.

#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;
};

class VIScene {
public:
    int SetPersonalLight(const VIVect3 &position, float range, const VIColor32F &color);
    char unknown0[0x2A18];
    VIVect3 lightPosition;
    float lightRange;
    VIColor32F lightColor;
};

int VIScene::SetPersonalLight(const VIVect3 &position, float range, const VIColor32F &color)
{
    lightPosition = position;
    lightRange = range;
    lightColor = color;
    return 0;
}
