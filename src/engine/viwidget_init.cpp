// VIWidget: buttons, checkboxes, and the text of an input field. The class is partial.
#include "vimath.h"

class VIString {
public:
    static unsigned short *strcpy16(unsigned short *to, unsigned int size, const unsigned short *from);
    static unsigned int strlen16(const unsigned short *s);
};

enum VIWidgetType { WIDGET_BUTTON = 1, WIDGET_EDIT = 2, WIDGET_CHECKBOX = 3, WIDGET_COMBO = 4 };

class VIWidget {
public:
    int InitButton(const unsigned short *text, VIVect2I location, int style, unsigned int id);
    int InitCheckbox(const unsigned short *text, int checked, VIVect2I location);
    int InitEdit(const unsigned short *text, int width, VIVect2I location, int style, unsigned int id);
    int InitCombo(const unsigned short *text, int width, VIVect2I location, int style, const unsigned short **items, int count, int selected);
    int InitCombo(const unsigned short *text, int width, VIVect2I location, int style, int first, int last, int selected);
    void SetValue(const unsigned short *text);

    int type;                   // 0x00
    unsigned short label[32];   // 0x04
    VIVect2I location;          // 0x44
    int f4C;                    // 0x4C
    int f50;                    // 0x50
    unsigned short *value;      // 0x54
    int selected;               // 0x58
    int f5C;
    unsigned int f60;           // 0x60
    int visible;                // 0x64: rows of the open list
    int f68;                    // 0x68
    int f6C;                    // 0x6C
    int f70;                    // 0x70
    int items;                  // 0x74: the texts, or the first number
    int count;                  // 0x78
};

int VIWidget::InitButton(const unsigned short *text, VIVect2I at, int style, unsigned int id)
{
    type = WIDGET_BUTTON;
    VIString::strcpy16(label, 64, text);
    location = at;
    f60 = id;
    f4C = style;
    f70 = 0;
    return 0;
}

int VIWidget::InitCheckbox(const unsigned short *text, int checked, VIVect2I at)
{
    type = WIDGET_CHECKBOX;
    VIString::strcpy16(label, 64, text);
    location = at;
    f50 = checked;
    f4C = 0;
    f70 = 0;
    f60 = 0;
    return 0;
}

int VIWidget::InitEdit(const unsigned short *text, int width, VIVect2I at, int style, unsigned int id)
{
    unsigned short empty[1];
    type = WIDGET_EDIT;
    VIString::strcpy16(label, 64, text);
    location = at;
    f50 = width;
    f4C = style;
    f60 = id;
    f70 = 0;
    empty[0] = 0;
    SetValue(empty);
    return 0;
}

#ifdef NONMATCHING
// 37/54: two saved registers are the other way round.
int VIWidget::InitCombo(const unsigned short *text, int width, VIVect2I at, int style, const unsigned short **newItems, int newCount, int newSelected)
{
    type = WIDGET_COMBO;
    VIString::strcpy16(label, 64, text);
    f60 = 0;
    location = at;
    items = (int)newItems;
    f50 = width;
    f4C = style;
    selected = newSelected;
    count = newCount;
    visible = newCount < 4 ? newCount : 3;
    f70 = 0;
    f68 = 0;
    f6C = 0;
    return 0;
}
#endif

#ifdef NONMATCHING
// 37/54: two saved registers are the other way round.
int VIWidget::InitCombo(const unsigned short *text, int width, VIVect2I at, int style, int first, int last, int newSelected)
{
    type = WIDGET_COMBO;
    VIString::strcpy16(label, 64, text);
    f60 = 2;
    location = at;
    items = first;
    f50 = width;
    f4C = style;
    selected = newSelected;
    count = last - first + 1;
    visible = count < 4 ? count : 3;
    f70 = 0;
    f68 = 0;
    f6C = 0;
    return 0;
}
#endif

void VIWidget::SetValue(const unsigned short *text)
{
    if (text) {
        if (value)
            delete[] value;
        value = new unsigned short[VIString::strlen16(text) + 1];
        int size = VIString::strlen16(text) + 1;
        VIString::strcpy16(value, size * 2, text);
    }
}
