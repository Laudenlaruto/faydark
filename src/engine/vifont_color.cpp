// VIFont: the color of its text. The classes are partial.
#include "vicolor.h"

class VIFont {
public:
    void SetTextColor(const VIColor32 &color);

    VIColor32F textColor;       // 0x00
};

void VIFont::SetTextColor(const VIColor32 &color)
{
    textColor = color;
}
