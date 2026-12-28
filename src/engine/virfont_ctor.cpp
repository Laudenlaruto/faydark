// VIRFont constructor.
class VIRFont {
public:
    int f0, f4;
    char pad8[0x54 - 8];
    int f54;
    VIRFont();
    int Clear();
};

VIRFont::VIRFont()
{
    f4 = 0;
    f0 = 0;
    f54 = 0;
    Clear();
}
