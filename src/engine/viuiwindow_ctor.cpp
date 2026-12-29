// srs/VIUIWindow: the constructor. The class is partial.
#include "vicolor.h"

class VIVect2I {
public:
    int x, y;

    VIVect2I() { x = 0; y = 0; }
};

class VIUIWindow {
public:
    VIUIWindow();

    int f0;
    VIVect2I f4;                    // 0x004
    VIVect2I fC;                    // 0x00C
    VIVect2I f14;                   // 0x014
    char pad1C[0x24 - 0x1C];
    int f24;
    int f28;
    int f2C;
    char title[0x100];              // 0x030
    VIColor32F colors[3];           // 0x130
    long f160;
};

VIUIWindow::VIUIWindow()
{
    f24 = 0;
    f28 = 0;
    f2C = 0;
    title[0] = 0;
    f160 = 0;
}
