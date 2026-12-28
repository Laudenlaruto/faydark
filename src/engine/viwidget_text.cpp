// VIWidget: where its tick stands, and cutting a text to a width. The classes are partial.
#include "vimath.h"

class VIRaster;
class VIDictionary;

class VIString {
public:
    static unsigned short *strcpy16(unsigned short *to, unsigned int size, const unsigned short *from);
    static unsigned int strlen16(const unsigned short *s);
};

class VIFont {
public:
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text);

    int unknown0[4];
};

class VIUI {
public:
    char pad0[56];
    VIFont font;                // 0x38
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

enum VIWidgetType { WIDGET_NONE, WIDGET_BUTTON, WIDGET_EDIT, WIDGET_CHECKBOX, WIDGET_COMBO };

class VIWidget {
public:
    VIVect2I TickPos(VIUI *ui) const;
    unsigned short *FitString(VIUI *ui, const unsigned short *text, int width, int hidden);

    VIWidgetType type;          // 0x00
    unsigned short label[32];   // 0x04
    VIVect2I location;          // 0x44
    int f4C;
    int f50;                    // 0x50: the end of the label if it is negative
};

VIVect2I VIWidget::TickPos(VIUI *ui) const
{
    VIVect2I offset(-22, 6);
    switch (type) {
    case WIDGET_BUTTON:
        return location + offset;
    case WIDGET_EDIT:
    case WIDGET_CHECKBOX:
    case WIDGET_COMBO:
        if (f50 < 0) {
            int width = ui->font.GetStringWidth(ui->raster, ui->dictionary, label);
            return VIVect2I(location.x + f50 - width, location.y) + offset;
        }
        return VIVect2I(f50, location.y) + offset;
    default:
        return VIVect2I(0, 0);
    }
}

static unsigned short sFitString[128];

unsigned short *VIWidget::FitString(VIUI *ui, const unsigned short *text, int width, int hidden)
{
    if (!text) {
        sFitString[0] = 0;
        return sFitString;
    }
    VIString::strcpy16(sFitString, sizeof(sFitString), text);
    int length = VIString::strlen16(sFitString);
    while (ui->font.GetStringWidth(ui->raster, ui->dictionary, sFitString) > width) {
        length--;
        sFitString[length] = 0;
    }
    if (hidden) {
        for (int i = 0; i < length; i++)
            sFitString[i] = '*';
    }
    return sFitString;
}
