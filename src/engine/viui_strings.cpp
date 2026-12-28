// VIUI: strings with a shadow. The classes are partial.

class VIRaster;
class VIDictionary;

struct VIColor32F {
    float r, g, b, a;
    VIColor32F() {}
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIFont {
public:
    void SetTextColor(const VIColor32F &newColor);
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y);
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y, unsigned int width);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y, unsigned int width);

    VIColor32F color;           // 0x00
};

class VIUI {
public:
    int DrawStringEx(const char *text, int x, int y, VIColor32F color, int shadow);
    int DrawStringEx(const unsigned short *text, int x, int y, VIColor32F color, int shadow);
    int DrawCenteredStringEx(const char *text, int x, int y, VIColor32F color, unsigned int width, int shadow);
    int DrawCenteredStringEx(const unsigned short *text, int x, int y, VIColor32F color, unsigned int width, int shadow);

    char pad0[56];
    VIFont font;                // 0x38
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

int VIUI::DrawStringEx(const char *text, int x, int y, VIColor32F color, int shadow)
{
    VIColor32F old = font.color;
    if (shadow) {
        VIColor32F black(0.0f, 0.0f, 0.0f, color.a);
        font.SetTextColor(black);
        font.DrawString(raster, dictionary, text, x + 2, y + 2);
    }
    font.SetTextColor(color);
    font.DrawString(raster, dictionary, text, x, y);
    font.SetTextColor(old);
    return 0;
}

int VIUI::DrawStringEx(const unsigned short *text, int x, int y, VIColor32F color, int shadow)
{
    VIColor32F old = font.color;
    if (shadow) {
        VIColor32F black(0.0f, 0.0f, 0.0f, color.a);
        font.SetTextColor(black);
        font.DrawString(raster, dictionary, text, x + 2, y + 2);
    }
    font.SetTextColor(color);
    font.DrawString(raster, dictionary, text, x, y);
    font.SetTextColor(old);
    return 0;
}

int VIUI::DrawCenteredStringEx(const char *text, int x, int y, VIColor32F color, unsigned int width, int shadow)
{
    VIColor32F old = font.color;
    if (shadow) {
        VIColor32F black(0.0f, 0.0f, 0.0f, color.a);
        font.SetTextColor(black);
        font.DrawCenteredString(raster, dictionary, text, x + 2, y + 2, width);
    }
    font.SetTextColor(color);
    font.DrawCenteredString(raster, dictionary, text, x, y, width);
    font.SetTextColor(old);
    return 0;
}

int VIUI::DrawCenteredStringEx(const unsigned short *text, int x, int y, VIColor32F color, unsigned int width, int shadow)
{
    VIColor32F old = font.color;
    if (shadow) {
        VIColor32F black(0.0f, 0.0f, 0.0f, color.a);
        font.SetTextColor(black);
        font.DrawCenteredString(raster, dictionary, text, x + 2, y + 2, width);
    }
    font.SetTextColor(color);
    font.DrawCenteredString(raster, dictionary, text, x, y, width);
    font.SetTextColor(old);
    return 0;
}
