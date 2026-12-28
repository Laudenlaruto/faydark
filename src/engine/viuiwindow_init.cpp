// VIUIWindow: Init, its colors and the pulse of the arrows. The classes are partial.
#include "vimath.h"

extern "C" float sinf(float x);

class VIRaster;
class VIDictionary;

class VITimer {
public:
    static long GetTime();
};

class VIFont {
public:
    int GetHeight(VIRaster *raster, VIDictionary *dictionary);

    int unknown;
};

class VIUI {
public:
    char pad0[56];
    VIFont font;                // 0x38
    char pad3C[72 - 60];
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

struct VIColor32F {
    float r, g, b, a;
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIUIWindow {
public:
    int Init(VIUI *newUI, const VIVect2I &center, const VIVect2I &middle, int width, int rowCount, int newFlags);
    int Init(VIUI *newUI, const VIVect2I &center, const VIVect2I &middle, const VIVect2I &newSize, int newFlags);
    void SetUiColors();
    float TickPulse() const;

    VIUI *ui;                   // 0x000
    VIVect2I at;                // 0x004
    VIVect2I middle;            // 0x00C
    VIVect2I size;              // 0x014
    int scroll;                 // 0x01C
    int rows;                   // 0x020
    int state;                  // 0x024
    float openAmount;           // 0x028
    char pad2C[0x130 - 0x2C];
    VIColor32F colors[3];       // 0x130
    long tickStart;             // 0x160
    int flags;                  // 0x168
};

#ifdef NONMATCHING
// 45/52: the constant after the last call is in another register.
int VIUIWindow::Init(VIUI *newUI, const VIVect2I &newAt, const VIVect2I &newMiddle, int width, int rowCount, int newFlags)
{
    ui = newUI;
    int rowHeight = ui->font.GetHeight(ui->raster, ui->dictionary) - 4;
    at = newAt;
    middle = newMiddle;
    size.x = width;
    scroll = 18;
    size.y = rowCount * rowHeight + 36;
    rows = rowCount;
    SetUiColors();
    flags = newFlags;
    state = 1;
    return 0;
}
#endif

#ifdef NONMATCHING
// 39/48: as above.
int VIUIWindow::Init(VIUI *newUI, const VIVect2I &newAt, const VIVect2I &newMiddle, const VIVect2I &newSize, int newFlags)
{
    ui = newUI;
    ui->font.GetHeight(ui->raster, ui->dictionary);
    at = newAt;
    middle = newMiddle;
    size = newSize;
    scroll = 0;
    rows = 0;
    SetUiColors();
    flags = newFlags;
    state = 1;
    return 0;
}
#endif

// Between 0 and 1, slower while the window opens.
float VIUIWindow::TickPulse() const
{
    float amount = 1.0f - openAmount;
    amount = 1.0f - amount * amount;
    float phase = (VITimer::GetTime() - tickStart) * 0.01f;
    if (phase > 6.2831853f)
        phase -= 6.2831853f;
    return amount * (sinf(phase + 1.5707963f) * 0.5f + 0.5f);
}

void VIUIWindow::SetUiColors()
{
    colors[0] = VIColor32F(0.0f, 0.0f, 0.0f, 1.0f);
    colors[1] = VIColor32F(10 / 255.0f, 50 / 255.0f, 70 / 255.0f, 1.0f);
    colors[2] = VIColor32F(0.4f, 0.4f, 0.4f, 1.0f);
}
