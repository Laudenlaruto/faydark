// Small accessors of srs/VIUITextScroll. The classes are partial: only the members these functions touch.

#include "viparticle.h"

enum VIUICOLOR {};

class VIUITextScroll {
public:
    int TextScroll(const unsigned short *a0, VIUICOLOR a1, int a2);
    int TextScroll(const unsigned short *a0, const VIColor32F &a1, int a2);
    void SetOn(int a0);
    int Reset();

    char pad0[0x130 - 0x0];
    VIColor32F colors[4];
    char pad170[0x174 - 0x170];
    int f174;
    int f178;
    int f17C;
    char pad180[0x184 - 0x180];
    int f184;
};

void VIUITextScroll::SetOn(int a0)
{
    f184 = a0;
}

int VIUITextScroll::Reset()
{
    f178 = 1;
    f17C = 0x1E;
    f174 = 0;
    return 0;
}

int VIUITextScroll::TextScroll(const unsigned short *a0, VIUICOLOR a1, int a2)
{
    return TextScroll(a0, colors[a1], a2);
}
