// VIUI: bars with a text in them, and filled rectangles. The classes are partial.

class VIVect2I {
public:
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

struct VIColor32F { float r, g, b, a; };
enum VIUITexId {};
enum VIAlphaBlendMode {};

class VIString {
public:
    static unsigned short *str8to16(unsigned short *to, unsigned int size, const char *from);
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown[4];
};

class VIRaster {
public:
    int SetSolidFillUIMaterial();
    int BeginTriFan();
    int Color(const VIColor32F &color);
    int Vertex(const VIVect2I &at);
    int EndTriFan();
};

class VIUI {
public:
    int BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(const char *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(unsigned short text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(const unsigned short *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, VIUITexId right, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(const char *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, VIUITexId right, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int BlitBar(unsigned short text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, VIUITexId right, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow);
    int FillRectangle(const VIVect2I *corners, const VIColor32F *color);

    VIStringTable strings;      // 0x00
    VIStringTable icons;        // 0x10
    int f20[4];
    int language;               // 0x30
    int f34[5];
    VIRaster *raster;           // 0x48
};

int VIUI::FillRectangle(const VIVect2I *corners, const VIColor32F *color)
{
    raster->SetSolidFillUIMaterial();
    VIVect2I second(corners[1].x, corners[0].y);
    VIVect2I fourth(corners[0].x, corners[1].y);
    raster->BeginTriFan();
    raster->Color(*color);
    raster->Vertex(corners[0]);
    raster->Vertex(second);
    raster->Vertex(corners[1]);
    raster->Vertex(fourth);
    return raster->EndTriFan();
}

int VIUI::BlitBar(const char *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow)
{
    unsigned short wide[256];
    VIString::str8to16(wide, sizeof(wide), text);
    return BlitBar(wide, color, at, left, middle, width, mode, alpha, flags, shadow);
}

int VIUI::BlitBar(unsigned short text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow)
{
    return BlitBar(strings.GetString(text, language), color, at, left, middle, width, mode, alpha, flags, shadow);
}

int VIUI::BlitBar(const char *text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, VIUITexId right, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow)
{
    unsigned short wide[256];
    VIString::str8to16(wide, sizeof(wide), text);
    return BlitBar(wide, color, at, left, middle, right, width, mode, alpha, flags, shadow);
}

int VIUI::BlitBar(unsigned short text, VIColor32F color, VIVect2I at, VIUITexId left, VIUITexId middle, VIUITexId right, int width, VIAlphaBlendMode mode, float alpha, unsigned int flags, int shadow)
{
    return BlitBar(strings.GetString(text, language), color, at, left, middle, right, width, mode, alpha, flags, shadow);
}
