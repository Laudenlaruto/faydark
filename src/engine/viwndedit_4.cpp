// srs/VIWndEdit.

#include "vimath.h"

class VITimer {
public:
    static long GetTime();
};

class VIString {
public:
    static int str8to16(unsigned short *out, unsigned int size, const char *in);
    static unsigned short *strcpy16(unsigned short *out, unsigned int size, const unsigned short *in);
};

class VIWndEdit {
public:
    void ResetBlink();
    void SetTitle(const unsigned short *text);
    void SetTitle(const char *text);
    VIVect2I LR() const;
    void SetCenter(const VIVect2I &center);
    char unknown0[0x38];
    VIVect2I leftTop;
    VIVect2I size;
    unsigned short title[0xA0];
    int rows;
    char unknown18C[0x1A0 - 0x18C];
    long blink;
};

void VIWndEdit::ResetBlink()
{
    blink = VITimer::GetTime();
}

void VIWndEdit::SetTitle(const unsigned short *text)
{
    title[0] = 0;
    VIString::strcpy16(title, 0x80, text);
}

void VIWndEdit::SetTitle(const char *text)
{
    title[0] = 0;
    VIString::str8to16(title, 0x80, text);
}

VIVect2I VIWndEdit::LR() const
{
    return leftTop + size;
}

void VIWndEdit::SetCenter(const VIVect2I &center)
{
    leftTop.x = center.x - 0xE2;
    leftTop.y = center.y - ((rows * 17 + 0xCB) >> 1);
}
