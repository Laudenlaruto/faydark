// srs/VIRFont.

class VIRFont {
public:
    int CalcMaxWidth(int count, unsigned char *widths);
    char unknown0[0x18];
    int maxWidth;
};

int VIRFont::CalcMaxWidth(int count, unsigned char *widths)
{
    maxWidth = 0;
    for (int i = 0; i < count; i++)
        maxWidth = widths[i] < maxWidth ? maxWidth : widths[i];
    return 0;
}
