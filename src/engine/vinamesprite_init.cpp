// VINameSprite: Init. The classes are partial.

extern "C" char *strncpy(char *to, const char *from, unsigned int size);

struct VIColor32F {
    float r, g, b, a;
};

class VIRaster {
public:
    int ShareFont(int font);
};

class VINameSprite {
public:
    int Init(const char *newName, int newFont, const VIColor32F &newColor, VIRaster *raster);

    int unknown0[16];
    int font;                   // 0x40
    char name[32];              // 0x44
    VIColor32F color;           // 0x64
};

int VINameSprite::Init(const char *newName, int newFont, const VIColor32F &newColor, VIRaster *raster)
{
    strncpy(name, newName, 31);
    name[31] = 0;
    font = newFont;
    color = newColor;
    if (raster && raster->ShareFont(newFont) < 0)
        return -1;
    return 0;
}
