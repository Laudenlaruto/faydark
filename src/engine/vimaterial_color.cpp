// VIMaterial: the colour of a layer. The classes are partial.
#include "vimath.h"

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
};

struct VIMaterialLayer {
    int texture;                // 0x00
    int flags;                  // 0x04
    VIColor32 color;            // 0x08
    int blendMode;              // 0x0C
    VIMatrix33 matrix;          // 0x10
    float lodBias;              // 0x34
    VIVect2 uvRate;             // 0x38
    long unknown40[10];         // 0x40: 64-bit, as the addresses of a layer's fields show
};

class VIMaterial {
public:
    VIColor32 GetLayerColor(int layer) const;

    int unknown0[12];
    VIMaterialLayer layers[3];  // 0x30
};

VIColor32 VIMaterial::GetLayerColor(int layer) const
{
    return layers[layer].color;
}
