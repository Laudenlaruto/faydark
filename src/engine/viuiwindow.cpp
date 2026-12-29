// Small accessors of srs/VIUIWindow. The classes are partial: only the members these functions touch.

class VITimer {
public:
    static long GetTime();
};

class VIStringTable {
public:
    unsigned short *GetString(int id, int language);

    char pad0[0x30];
    int language;               // 0x30
};

class VIString {
public:
    static int str8to16(unsigned short *out, unsigned int size, const char *in);
};

extern unsigned short sConvert16[];

#include "viparticle.h"

enum VIUICOLOR {};

class VIUIWindow {
public:
    int TextBox(const unsigned short *a0, int a1, int a2, int a3, int a4, VIUICOLOR a5, unsigned int a6);
    int TextBox(const unsigned short *a0, int a1, int a2, int a3, int a4, const VIColor32F &a5, unsigned int a6);
    ~VIUIWindow();
    void Free();
    unsigned short *T(const char *text);
    const unsigned short *T(const unsigned short *text);
    unsigned short *T(unsigned short id);
    void ResetTickPulse();
    int CountLines(const unsigned short *a0, int a1);
    int IsOpening() const;
    int IsOpen() const;
    void Open(bool now);
    int IsClosing() const;
    int IsClosed() const;
    void Close(bool now);

    VIStringTable *strings;     // 0x00
    char pad4[0x24 - 0x4];
    int f24;
    float openAmount;           // 0x28: 0 closed, 1 open
    float openDirection;        // 0x2C: 1 opening, -1 closing
    char pad30[0x130 - 0x30];
    VIColor32F colors[3];
    long tickStart;             // 0x160
};

void VIUIWindow::Free()
{
    f24 = 0;
}

VIUIWindow::~VIUIWindow()
{
}

unsigned short *VIUIWindow::T(const char *text)
{
    VIString::str8to16(sConvert16, 0x800, text);
    return sConvert16;
}

const unsigned short *VIUIWindow::T(const unsigned short *text)
{
    return text;
}

#ifdef NONMATCHING
// Retail does not make the GetString call a tail call.
unsigned short *VIUIWindow::T(unsigned short id)
{
    return strings->GetString(id, strings->language);
}
#endif

void VIUIWindow::ResetTickPulse()
{
    tickStart = VITimer::GetTime();
}

int VIUIWindow::IsOpening() const
{
    int result = 0;
    if (openAmount < 1.0f)
        result = openDirection == 1.0f;
    return result;
}

int VIUIWindow::IsOpen() const
{
    return openAmount == 1.0f;
}

void VIUIWindow::Open(bool now)
{
    if (now)
        openAmount = 1.0f;
    openDirection = 1.0f;
}

int VIUIWindow::IsClosing() const
{
    int result = 0;
    if (openAmount > 0.0f)
        result = openDirection == -1.0f;
    return result;
}

int VIUIWindow::IsClosed() const
{
    return openAmount == 0.0f;
}

void VIUIWindow::Close(bool now)
{
    if (now)
        openAmount = 0.0f;
    openDirection = -1.0f;
}

int VIUIWindow::TextBox(const unsigned short *a0, int a1, int a2, int a3, int a4, VIUICOLOR a5, unsigned int a6)
{
    return TextBox(a0, a1, a2, a3, a4, colors[a5], a6);
}

int VIUIWindow::CountLines(const unsigned short *a0, int a1)
{
    return TextBox(a0, 0, 0, a1, 0x100, (VIUICOLOR)0, -1);
}
