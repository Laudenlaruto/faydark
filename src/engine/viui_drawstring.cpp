// VIUI: a text in its own colour, with a shadow if it is wanted. The classes are partial.

struct VIColor32F {
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }

    float r, g, b, a;
};

class VIRaster;
class VIDictionary;

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown0[12];
};

class VIFont {
public:
    void SetTextColor(const VIColor32F &color);
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y, unsigned int flags);

    VIColor32F color;           // 0x00
};

class VIUI {
public:
    const unsigned short *String(int id) { return strings.GetString(id, language); }
    int DrawStringEx(unsigned short id, int x, int y, VIColor32F color, int shadow);
    int DrawCenteredStringEx(unsigned short id, int x, int y, VIColor32F color, unsigned int flags, int shadow);

    VIStringTable strings;      // 0x00
    int language;               // 0x30
    int f34;
    VIFont font;                // 0x38
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

#ifdef NONMATCHING
// 82/85: the first argument is set elsewhere.
int VIUI::DrawStringEx(unsigned short id, int x, int y, VIColor32F color, int shadow)
{
    VIColor32F old = font.color;
    int shadowX = x + 2;
    int shadowY = y + 2;
    if (shadow) {
        VIColor32F black(0.0f, 0.0f, 0.0f, color.a);
        font.SetTextColor(black);
        font.DrawString(raster, dictionary, String(id), shadowX, shadowY);
    }
    font.SetTextColor(color);
    font.DrawString(raster, dictionary, String(id), x, y);
    font.SetTextColor(old);
    return 0;
}
#endif

#ifdef NONMATCHING
// 87/90: the same.
int VIUI::DrawCenteredStringEx(unsigned short id, int x, int y, VIColor32F color, unsigned int flags, int shadow)
{
    VIColor32F old = font.color;
    int shadowX = x + 2;
    int shadowY = y + 2;
    if (shadow) {
        VIColor32F black(0.0f, 0.0f, 0.0f, color.a);
        font.SetTextColor(black);
        font.DrawCenteredString(raster, dictionary, String(id), shadowX, shadowY, flags);
    }
    font.SetTextColor(color);
    font.DrawCenteredString(raster, dictionary, String(id), x, y, flags);
    font.SetTextColor(old);
    return 0;
}
#endif
