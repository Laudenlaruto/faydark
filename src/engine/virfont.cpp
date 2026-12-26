// Small accessors of srs/VIRFont. The classes are partial: only the members these functions touch.

class VIRFont {
public:
    ~VIRFont();
    void Clear();
    int IsPalettized();
    int PixelStore();
    int PalettePixelStore();

    char pad0[0x1C - 0x0];
    int f1C;
    int f20;
    char pad24[0x34 - 0x24];
    int f34;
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
