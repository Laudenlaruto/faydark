// Small members of srs/VIFont. The class is partial: only the members these functions touch.

#include "viparticle.h"

class VIFont {
public:
    VIFont();
    void SetTextColor(const VIColor32F &a0);

    float f0;
    float f4;
    float f8;
    float fC;
};

VIFont::VIFont()
{
    f0 = 1.0f;
    f4 = 1.0f;
    f8 = 1.0f;
    fC = 1.0f;
}

void VIFont::SetTextColor(const VIColor32F &a0)
{
    *(VIColor32F *)this = a0;
}
