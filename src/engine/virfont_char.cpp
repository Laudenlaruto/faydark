// VIRFont: the picture and palette of a character. The class is partial.

enum VIPixelStore {};

class VIRFont {
public:
    struct Char {
        int offset;             // 0x00
        unsigned short size;    // 0x04
        unsigned short code;    // 0x06
        int unknown8;
    };

    int Palette(int &size, VIPixelStore &store, unsigned char **data);
    int BeginChar(unsigned short code, int &size, unsigned char **data);

    char pad0[32];
    VIPixelStore paletteStore;  // 0x20
    int current;                // 0x24
    char pad28[52 - 40];
    int paletteSize;            // 0x34
    char pad38[64 - 56];
    Char *chars;                // 0x40
    int f44;
    unsigned char *palette;     // 0x48
    char pad4C[84 - 76];
    unsigned char *bits;        // 0x54
};

int VIRFont::Palette(int &size, VIPixelStore &store, unsigned char **data)
{
    if (!paletteSize)
        return -1;
    size = paletteSize;
    store = paletteStore;
    *data = palette;
    return 0;
}

int VIRFont::BeginChar(unsigned short code, int &size, unsigned char **data)
{
    Char *c = &chars[current];
    c->code = code;
    size = c->size;
    *data = bits + c->offset;
    return 0;
}
