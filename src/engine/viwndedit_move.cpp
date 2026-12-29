// VIWndEdit: breaking the text into lines, and moving the caret and the cursor on the keyboard for the pad. The class is partial.
#include "viuiwindow.h"

extern "C" {
void *memset(void *to, int value, unsigned int size);
void *memcpy(void *to, const void *from, unsigned int size);
}

class VITimer {
public:
    static long GetTime();
};

extern signed char sKeyMap[6][11];

class VIWndEdit : public VIWnd {
public:
    struct Line {
        const unsigned short *start;
        short length;           // 0x04
        short newline;          // 0x06
    };

    virtual ~VIWndEdit();
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *wnd, int message, int a, int b);

    void OnDrawSelf();
    void ComputeTextRows();
    int GetCaretPos(VIVect2I *position)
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
    void SetMaxTextLen(int length);
    int Backspace();
    int Insert(unsigned short c);
    int CaretOffset();
    bool SetCaretOffset(int offset);
    void ResetBlink() { blinkTime = VITimer::GetTime(); }
    bool MoveCaretUp();
    bool MoveCaretDown();
    void MoveCursor(int x, int y);
    void PlayActionSound(bool ok) { UI()->SoundPlay(ok ? VIUISOUND_KEY : VIUISOUND_NO); }

    int id;                     // 0x024
    int value;                  // 0x028
    int upper;                  // 0x02C
    int shifted;                // 0x030
    int capsLock;               // 0x034
    VIVect2I leftTop;           // 0x038
    VIVect2I size;              // 0x040
    unsigned short title[128];  // 0x048
    VIVect2I cursor;            // 0x148: on the keyboard that is drawn
    VIVect2I oldCursor;         // 0x150
    VIVect2I struck;            // 0x158
    float struckLight;          // 0x160
    float cursorLight;          // 0x164
    float fade;                 // 0x168
    float blink;                // 0x16C
    int blinkOn;                // 0x170
    long keyTime;               // 0x178
    int pressed;                // 0x180
    float repeatDelay;          // 0x184
    int displayRows;            // 0x188
    int hidden;                 // 0x18C: 1: shown as *
    int topRow;                 // 0x190
    int caret;                  // 0x194
    int selection;              // 0x198
    int f19C;
    long blinkTime;             // 0x1A0
    unsigned short *text;       // 0x1A8
    int maxLength;              // 0x1AC
    Line *lines;                // 0x1B0
    int lineCount;              // 0x1B4
    int multiline;              // 0x1B8
    int spaces;                 // 0x1BC: whether they are allowed
};

void VIWndEdit::ComputeTextRows()
{
    unsigned short row[256];
    VIUI *ui = UI();
    int space = 0;
    int i;
    int count = maxLength;
    Line *line = lines;
    for (i = 0; i < count; i++) {
        line[i].start = 0;
        line[i].length = 0;
        line[i].newline = 0;
    }
    lineCount = 0;
    const unsigned short *start = text;
    i = 0;
    while (text[i]) {
        int length = &text[i] - start;
        if (text[i] == ' ')
            space = i;
        if (text[i] == '\n') {
            lines[lineCount].start = start;
            lines[lineCount].newline = 1;
            lines[lineCount++].length = &text[i] - start + 1;
            i++;
            start = &text[i];
            space = 0;
        } else {
            memcpy(row, start, length * sizeof(unsigned short));
            row[&text[i] - start] = 0;
            if (ui->TextWidth(row) >= 389) {
                lines[lineCount].start = start;
                if (space) {
                    lines[lineCount].newline = 1;
                    lines[lineCount++].length = &text[space] - start + 1;
                    i = space + 1;
                    start = &text[i];
                } else {
                    lines[lineCount].newline = 1;
                    lines[lineCount++].length = &text[i] - start;
                    start = &text[i];
                }
                space = 0;
            } else {
                i++;
            }
        }
    }
    if (&text[i] - start) {
        lines[lineCount].start = start;
        lines[lineCount++].length = &text[i] - start;
    }
}

bool VIWndEdit::MoveCaretUp()
{
    VIVect2I position;
    unsigned short row[256];
    VIUI *ui = UI();
    ResetBlink();
    GetCaretPos(&position);
    if (position.y == 0)
        return false;
    if (!lines[position.y].start) {
        caret = 0;
        for (int i = 0; i < position.y - 1; i++)
            caret += lines[i].length;
        return true;
    }
    if (selection == -1) {
        memcpy(row, lines[position.y].start, position.x * sizeof(unsigned short));
        row[position.x] = 0;
        selection = ui->TextWidth(row);
    }
    Line *line = &lines[position.y - 1];
    for (int i = 0; i < line->length; i++) {
        memcpy(row, line->start, (i + 1) * sizeof(unsigned short));
        row[i + 1] = 0;
        if (ui->TextWidth(row) > selection) {
            caret = caret - position.x - (line->length - i);
            return true;
        }
    }
    caret = caret - position.x - 1;
    return true;
}

bool VIWndEdit::MoveCaretDown()
{
    VIVect2I position;
    unsigned short row[256];
    VIUI *ui = UI();
    ResetBlink();
    GetCaretPos(&position);
    if (!lines[position.y + 1].start) {
        if (!lines[position.y].newline)
            return false;
        caret += lines[position.y].length - position.x;
        return true;
    }
    if (!lines[position.y].start)
        return false;
    if (selection == -1) {
        memcpy(row, lines[position.y].start, position.x * sizeof(unsigned short));
        row[position.x] = 0;
        selection = ui->TextWidth(row);
    }
    Line *line = &lines[position.y + 1];
    for (int i = 0; i < line->length; i++) {
        memcpy(row, line->start, (i + 1) * sizeof(unsigned short));
        row[i + 1] = 0;
        if (ui->TextWidth(row) > selection) {
            caret += lines[position.y].length - position.x + i;
            return true;
        }
    }
    caret += lines[position.y].length - position.x + line->length - 1;
    return true;
}

// One key further; past the edge it goes on at the other side, and places without a key are left out.
void VIWndEdit::MoveCursor(int x, int y)
{
    VIVect2I step(x, y);
    UI()->SoundPlay(VIUISOUND_KEY);
    for (int axis = 0; axis < 2; axis++) {
        if (step[axis]) {
            int end, first;
            cursorLight = 0.0f;
            if (cursor.x != oldCursor.x || cursor.y != oldCursor.y)
                oldCursor = cursor;
            cursor[axis] += step[axis];
            if (step[axis] < 0) {
                first = axis == 0 ? 10 : 5;
                end = -1;
            } else {
                first = 0;
                end = axis == 0 ? 11 : 6;
            }
            if (cursor[axis] == end) {
                cursor[axis] = first;
                oldCursor = cursor;
            }
            while (!sKeyMap[cursor.y][cursor.x]) {
                cursor[axis] += step[axis];
                if (cursor[axis] == end) {
                    cursor[axis] = first;
                    oldCursor = cursor;
                }
            }
            if (cursor.x == 10)
                repeatDelay = 0.25f;
        }
    }
}
