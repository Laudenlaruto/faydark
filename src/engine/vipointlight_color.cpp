// VIPointLight colour accessors.
#include "vicolor.h"

class VIPointLight {
public:
    char pad0[0x40];
    VIColor32F color;       // 0x40
    int SetColor(VIColor32F &c);
    VIColor32F GetColor() const;
};

int VIPointLight::SetColor(VIColor32F &c)
{
    color = c;
    return 0;
}

VIColor32F VIPointLight::GetColor() const
{
    return color;
}
