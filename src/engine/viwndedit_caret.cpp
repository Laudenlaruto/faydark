// VIWndEdit: where the caret is. The class is partial.
#include "vimath.h"

class VIString {
public:
    static int strlen16(const unsigned short *s);
};

class VIWndEdit {
public:
    struct Line {
        int unknown0;
        short length;           // 0x04
        short newline;          // 0x06: the line ends with one
    };

    bool SetCaretOffset(int offset);
    int GetCaretPos(VIVect2I *position);

    char pad0[404];
    int caret;                  // 0x194
    int selection;              // 0x198
    char pad19C[424 - 412];
    unsigned short *text;       // 0x1A8
    int unknown1AC;
    Line *lines;                // 0x1B0
    int lineCount;              // 0x1B4
};

bool VIWndEdit::SetCaretOffset(int offset)
{
    int length = text ? VIString::strlen16(text) : 0;
    int wanted = offset < length ? offset : length;
    wanted = wanted < 0 ? 0 : wanted;
    selection = -1;
    bool changed = wanted != caret;
    caret = wanted;
    return changed;
}

int VIWndEdit::GetCaretPos(VIVect2I *position)
{
    int start = 0;
    for (int i = 0; i < lineCount; i++) {
        int length = lines[i].length;
        if (caret <= start + length) {
            if (lines[i].newline && caret - start == length) {
                position->x = 0;
                position->y = i + 1;
            } else {
                position->x = caret - start;
                position->y = i;
            }
            return 0;
        }
        start += length;
    }
    return -1;
}
