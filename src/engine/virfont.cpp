// Small accessors of srs/VIRFont. The classes are partial: only the members these functions touch.

class VIRaster;

class VIRFont {
public:
    int Lock(VIRaster &raster);
    int EndChar();
    ~VIRFont();
    void Clear();
    int IsPalettized();
    int PixelStore();
    int PalettePixelStore();

    int f0;
    int f4;
    int f8;
    char padC[0x1C - 0xC];
    int f1C;
    int f20;
    int f24;
    char pad28[0x34 - 0x28];
    int f34;
    char pad38[0x54 - 0x38];
    int f54;
};

int VIRFont::IsPalettized()
{
    return f34 != 0;
}

int VIRFont::PixelStore()
{
    return f1C;
}

int VIRFont::PalettePixelStore()
{
    return f20;
}

VIRFont::~VIRFont()
{
    Clear();
}

int VIRFont::EndChar()
{
    f24++;
    return 0;
}

int VIRFont::Lock(VIRaster &raster)
{
    if (f8)
        return -1;
    f8 = 1;
    return 0;
}
