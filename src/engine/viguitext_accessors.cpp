// Small members of srs/VIGUIText. The class is partial: only the members these functions touch.

class VIGUIStringDataModel {
public:
    void SetString(const char *a0);
};

#include "viparticle.h"

class VIGUIText {
public:
    void SetTextColor(VIColor32F a0);
    void SetRollColor(VIColor32F a0);
    VIColor32F GetTextColor();
    VIColor32F GetRollColor();
    void SetMaxChars(int a0);
    void SetEditLabel(const char *a0);

    char pad0[0x98 - 0x0];
    VIColor32F textColor;
    VIColor32F rollColor;
    char padB8[0xC4 - 0xB8];
    int fC4;
    char padC8[0xCC - 0xC8];
    char fCC;
};

void VIGUIText::SetMaxChars(int a0)
{
    if (a0 >= -1) {
        fC4 = a0;
    }
}

void VIGUIText::SetEditLabel(const char *a0)
{
    if (a0)
        ((VIGUIStringDataModel *)&fCC)->SetString(a0);
}

void VIGUIText::SetTextColor(VIColor32F a0)
{
    textColor = a0;
}

void VIGUIText::SetRollColor(VIColor32F a0)
{
    rollColor = a0;
}

VIColor32F VIGUIText::GetTextColor()
{
    return textColor;
}

VIColor32F VIGUIText::GetRollColor()
{
    return rollColor;
}
