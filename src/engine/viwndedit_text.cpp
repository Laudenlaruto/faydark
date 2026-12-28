// VIWndEdit: its text, and getting the focus. The class is partial.
#include "vimath.h"

extern "C" void *memmove(void *to, const void *from, unsigned int size);

class VITimer {
public:
    static long GetTime();
};

struct VIKeyMap {
    char unknown0[64];
    signed char mode;           // 0x40
};

extern VIKeyMap sKeyMap;
extern int sCompactKeyboard;

class VIWnd {
public:
    int OnMessage(VIWnd *wnd, int message, int a, int b);

    char pad0[44];
    int f2C;
    int f30;
    int f34;
    char pad38[328 - 56];
};

class VIWndEdit : public VIWnd {
public:
    struct Line {
        int start;
        short length;           // 0x04
        short newline;          // 0x06
    };

    void SetMaxTextLen(int length);
    int Backspace();
    int Insert(unsigned short c);
    void OnMessage(VIWnd *wnd, int message, int a, int b);
    int CaretOffset();
    bool SetCaretOffset(int offset);

    VIVect2I f148;              // 0x148
    int f150;
    int f154;
    VIVect2I f158;              // 0x158
    int f160;
    int f164;
    int f168;
    int f16C;
    int f170;
    int f174;
    long keyTime;               // 0x178
    int f180;
    int f184;
    char pad188[400 - 392];
    int f190;
    int caret;                  // 0x194
    int selection;
    int f19C;
    long blinkTime;             // 0x1A0
    unsigned short *text;       // 0x1A8
    int maxLength;              // 0x1AC
    Line *lines;                // 0x1B0
    int lineCount;              // 0x1B4
    int f1B8;
    int spaces;                 // 0x1BC: whether they are allowed
};

void VIWndEdit::SetMaxTextLen(int length)
{
    maxLength = length;
    if (text)
        delete[] text;
    if (lines)
        delete[] lines;
    text = new unsigned short[length];
    lines = new Line[length];
    text[0] = 0;
    int count = maxLength;
    Line *line = lines;
    for (int i = 0; i < count; i++) {
        line[i].start = 0;
        line[i].length = 0;
        line[i].newline = 0;
    }
    lineCount = 0;
    f190 = 0;
    SetCaretOffset(0);
}

int VIWndEdit::Backspace()
{
    blinkTime = VITimer::GetTime();
    if (CaretOffset() > 0) {
        memmove(text + CaretOffset() - 1, text + CaretOffset(), (maxLength - CaretOffset()) * 2);
        SetCaretOffset(CaretOffset() - 1);
        return 1;
    }
    return 0;
}

void VIWndEdit::OnMessage(VIWnd *wnd, int message, int a, int b)
{
    if (message == 295) {
        if ((VIWnd *)b == this) {
            keyTime = VITimer::GetTime();
            f170 = 1;
            f158.Set(0, 0);
            f34 = 0;
            f180 = 0;
            f148.Set(0, 0);
            f168 = 0;
            f16C = 0;
            f160 = 0;
            f184 = 0;
            sKeyMap.mode = f1B8 ? 6 : 0;
            f2C = 0;
            f30 = 0;
            sCompactKeyboard = 1;
        }
    } else {
        VIWnd::OnMessage(wnd, message, a, b);
    }
}

int VIWndEdit::Insert(unsigned short c)
{
    if (!spaces && c == ' ')
        return 0;
    if (CaretOffset() + 1 >= maxLength)
        return 0;
    blinkTime = VITimer::GetTime();
    memmove(text + CaretOffset() + 1, text + CaretOffset(), (maxLength - CaretOffset() - 1) * sizeof(unsigned short));
    text[maxLength - 1] = 0;
    text[CaretOffset()] = c;
    SetCaretOffset(CaretOffset() + 1);
    return 1;
}
