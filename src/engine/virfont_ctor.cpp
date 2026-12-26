// VIRFont constructor.
class VIRFont {
public:
    int f0, f4;
    char pad8[0x54 - 8];
    int f54;
    VIRFont();
    void Clear();
};

#ifdef NONMATCHING
// store order of the three zeroed members differs (6/9).
VIRFont::VIRFont()
{
    f0 = 0;
    f4 = 0;
    f54 = 0;
    Clear();
}
#endif
