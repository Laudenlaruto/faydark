// VIFader::Update: one step of the fade, and the black over the screen. The classes are partial.
#define VIVECT2I_CTOR
#include "vimath.h"

class VIColor32F {
public:
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VITimer {
public:
    static unsigned long GetTime();
};

class VIDictionary;

class VIRaster {
public:
    void SetMaterial(int material);
    void Begin2D();
    void End2D();
    void BeginTriStrip();
    void EndTriStrip();
    void Color(const VIColor32F &color);
    void Vertex(const VIVect2I &at);

    int unknown0[4437];
    int width;                  // 0x4554
    int height;                 // 0x4558
};

class VIFader {
public:
    void Update();

    VIRaster *raster;           // 0x00
    VIDictionary *dictionary;   // 0x04
    float value;                // 0x08: 0 nothing, 1 all black
    float target;               // 0x0C
    float rate;                 // 0x10: each second
    int material;               // 0x14
    unsigned long time;         // 0x18
};

#ifdef NONMATCHING
// 90/93: retail has the address of the second corner in v1, ours in v0.
void VIFader::Update()
{
    unsigned long now = VITimer::GetTime();
    float seconds = (long)(now - time) * 0.001f;
    time = now;
    value += rate * seconds;
    if (rate > 0.0f)
        value = value < target ? value : target;
    else
        value = value < target ? target : value;
    if (value > 0.0f) {
        raster->SetMaterial(material);
        raster->Begin2D();
        raster->BeginTriStrip();
        VIColor32F black(0.0f, 0.0f, 0.0f, value);
        raster->Color(black);
        raster->Vertex(VIVect2I(0, raster->height));
        raster->Vertex(VIVect2I(0, -1));
        raster->Vertex(VIVect2I(raster->width + 1, raster->height));
        raster->Vertex(VIVect2I(raster->width + 1, -1));
        raster->EndTriStrip();
        raster->End2D();
    }
}
#endif
