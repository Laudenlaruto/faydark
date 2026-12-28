// VIUIWindow: the width of a text, cutting it, and the scroll bar. The classes are partial.

class VIRaster;
class VIDictionary;

class VIVect2I {
public:
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

class VIString {
public:
    static unsigned int strlen16(const unsigned short *text);
    static unsigned short *strcat16(unsigned short *to, unsigned int size, const char *from);
};

class VIFont {
public:
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const char *text);
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text);

    int unknown;
};

enum VIUITexId {};
enum VIAlphaBlendMode {};

struct VIUITexture {
    VIUITexId id;               // 0x00
    int name;                   // 0x04
    VIVect2I at;                // 0x08
    VIVect2I size;              // 0x10
};

VIUITexture *GetUITexture(VIUITexId texture);

class VIUI {
public:
    int BlitVertBar(VIVect2I at, VIUITexId top, VIUITexId middle, VIUITexId bottom, int height, VIAlphaBlendMode mode, float alpha);
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);

    char pad0[56];
    VIFont font;                // 0x38
    char pad3C[72 - 60];
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

class VIUIWindow {
public:
    int TextWidth(const unsigned short *text);
    void AppendEllipsis(unsigned short *text, int width);
    void DrawVScroll(VIVect2I at, int height, float position, unsigned int flags);

    VIUI *ui;                   // 0x00
    char pad4[40 - 4];
    float openAmount;           // 0x28
};

// The buttons of the pad are written |a, |b...
int VIUIWindow::TextWidth(const unsigned short *text)
{
    unsigned short plain[1024];
    if (VIString::strlen16(text) >= 1024)
        return 0;
    const unsigned short *from = text;
    unsigned short *to = plain;
    int width = 0;
    while (*from) {
        if (*from == '|') {
            if (from[1] == 0)
                break;
            switch (from[1]) {
            case 'c':
            case 's':
            case 't':
            case 'x':
                width += 18;
                break;
            case '<':
            case '>':
            case 'e':
            case 'q':
            case 'r':
            case 'w':
                width += 16;
                break;
            case 'i':
            case 'o':
            case 'u':
            case 'y':
            case '{':
            case '}':
                width += 12;
                break;
            case '|':
                *to++ = '|';
                break;
            case 'A':
            case 'a':
                width += 27;
                break;
            case '&':
            case '(':
            case '*':
            case '7':
            case '8':
            case '9':
                width += 32;
                break;
            case 'V':
            case 'Z':
            case 'v':
            case 'z':
                width += 17;
                break;
            }
            from++;
        } else {
            *to++ = *from;
        }
        from++;
    }
    *to = 0;
    return ui->font.GetStringWidth(ui->raster, ui->dictionary, plain) + width;
}

void VIUIWindow::AppendEllipsis(unsigned short *text, int width)
{
    int length = VIString::strlen16(text);
    int dots = ui->font.GetStringWidth(ui->raster, ui->dictionary, "...");
    if (dots < width) {
        while (TextWidth(text) + dots >= width)
            text[--length] = 0;
        VIString::strcat16(text, (255 - VIString::strlen16(text)) * 2, "...");
    }
}

void VIUIWindow::DrawVScroll(VIVect2I at, int height, float position, unsigned int flags)
{
    VIVect2I bar(at);
    VIUITexture *knob = GetUITexture((VIUITexId)84);
    ui->BlitVertBar(bar, (VIUITexId)81, (VIUITexId)83, (VIUITexId)82, height, (VIAlphaBlendMode)3, openAmount);
    if (position >= 0.0f && position <= 1.0f) {
        bar.x -= 1;
        bar.y += (int)(position * (height - knob->size.y));
        ui->BlitEx(knob->id, bar, (VIAlphaBlendMode)3, openAmount, 0);
    }
}
