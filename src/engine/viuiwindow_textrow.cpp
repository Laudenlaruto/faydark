// VIUIWindow: a text in a row of the window. The classes are partial.

class VIRaster;
class VIDictionary;

struct VIColor32F {
    float r, g, b, a;
};

enum VIUICOLOR {};

class VIVect2I {
public:
    VIVect2I() { x = 0; y = 0; }
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

class VIFont {
public:
    int GetHeight(VIRaster *raster, VIDictionary *dictionary);

    int unknown0;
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

class VIUIWindow {
public:
    void Text(const unsigned short *text, int x, int row, const VIColor32F &color, unsigned int flags);
    void Text(const unsigned short *text, int x, int row, VIUICOLOR color, unsigned int flags);
    int TextBox(const unsigned short *text, int x, int row, int width, int rows, const VIColor32F &color, unsigned int flags);

    VIUI *ui;                   // 0x000
    int unknown4[2];
    int x;                      // 0x00C: of the middle
    int y;                      // 0x010
    int width;                  // 0x014
    int height;                 // 0x018
    int scroll;                 // 0x01C
    int unknown20[2];
    float fade;                 // 0x028
    int unknown2C[65];
    VIColor32F colors[1];       // 0x130
};
