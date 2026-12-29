// VIWndEdit::OnKeyDown: the keys of a keyboard and those of the pad on the keyboard that is drawn. The class is partial.
#include "viuiwindow.h"

class VITimer {
public:
    static long GetTime();
};

extern int sCompactKeyboard;
extern char sKeyMap[][11];

class VIWndEdit : public VIWnd {
public:
    virtual ~VIWndEdit();
    virtual void OnKeyDown(int key);

    bool Insert(unsigned short c);
    bool Backspace();
    int CaretOffset();
    bool SetCaretOffset(int offset);
    bool MoveCaretUp();
    bool MoveCaretDown();
    void MoveCursor(int x, int y);

    int id;                     // 0x024
    int value;                  // 0x028
    int upper;                  // 0x02C
    int shifted;                // 0x030
    int capsLock;               // 0x034
    int unknown38[68];
    VIVect2I cursor;            // 0x148: on the keyboard that is drawn
    VIVect2I oldCursor;         // 0x150
    VIVect2I struck;            // 0x158
    float struckLight;          // 0x160
    int unknown164[7];
    int pressed;                // 0x180
    float repeatDelay;          // 0x184
    int unknown188[6];
    long caretTime;             // 0x1A0
    unsigned short *text;       // 0x1A8
    int unknown1AC[3];
    int multiline;              // 0x1B8
};

void VIWndEdit::OnKeyDown(int key)
{
    VIUI *ui = UI();
    bool done;

    pressed = 0;
    if (key >= 'A' && key <= 'Z') {
        done = Insert(key);
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
    }
    if (key >= 'a' && key <= 'z') {
        done = Insert(key);
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
    }
    if (key >= '0' && key <= '9') {
        done = Insert(key);
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
    }
    switch (key) {
    case ' ':
    case '!':
    case '"':
    case '%':
    case '\'':
    case '(':
    case ')':
    case '+':
    case ',':
    case '-':
    case '.':
    case '/':
    case ':':
    case ';':
    case '=':
    case '?':
    case '@':
    case '_':
    case '~':
        done = Insert(key);
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 8:
        done = Backspace();
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 27:
        ui->SoundPlay(VIUISOUND_BACK);
        parent->OnMessage(this, 0x104, 0, 0);
        break;
    case 13:
        if (multiline) {
            done = Insert('\n');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        } else {
            parent->OnMessage(this, 0x103, id, value);
        }
        break;
    case 4:
        parent->OnMessage(this, 0x103, id, value);
        break;
    case 17:
        caretTime = VITimer::GetTime();
        done = SetCaretOffset(CaretOffset() - 1);
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 18:
        caretTime = VITimer::GetTime();
        done = SetCaretOffset(CaretOffset() + 1);
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 19:
        done = MoveCaretUp();
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 20:
        done = MoveCaretDown();
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 142:
        if (sCompactKeyboard)
            break;
        ui->SoundPlay(VIUISOUND_KEY);
        shifted = 1;
        break;
    case 141:
        if (sCompactKeyboard)
            break;
        if (multiline) {
            done = Insert('\n');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        }
        break;
    case 146:
        VIWnd::OnKeyDown(146);
        break;
    case 136:
        if (sCompactKeyboard)
            break;
        MoveCursor(-1, 0);
        pressed = key;
        repeatDelay = 0.45f;
        break;
    case 137:
        if (sCompactKeyboard)
            break;
        MoveCursor(1, 0);
        pressed = key;
        repeatDelay = 0.45f;
        break;
    case 138:
        if (sCompactKeyboard)
            break;
        MoveCursor(0, -1);
        pressed = key;
        repeatDelay = 0.45f;
        break;
    case 139:
        if (sCompactKeyboard)
            break;
        MoveCursor(0, 1);
        pressed = key;
        repeatDelay = 0.45f;
        break;
    case 143:
        ui->SoundPlay(VIUISOUND_KEY);
        parent->OnMessage(this, 0x103, id, value);
        break;
    case 132:
        if (sCompactKeyboard)
            break;
        done = Insert(' ');
        UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        break;
    case 133:
        if (sCompactKeyboard)
            break;
        if (*text == 0) {
            ui->SoundPlay(VIUISOUND_NO);
        } else {
            done = Backspace();
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
        }
        break;
    case 135:
        ui->SoundPlay(VIUISOUND_BACK);
        parent->OnMessage(this, 0x104, 0, 0);
        break;
    case 134: {
        if (sCompactKeyboard == 1)
            break;
        struck = cursor;
        struckLight = 1.0f;
        char c[2];
        c[1] = 0;
        c[0] = sKeyMap[cursor.y][cursor.x];
        switch (c[0]) {
        case 1:
            done = Backspace();
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 2:
            done = Insert(' ');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 3:
            ui->SoundPlay(VIUISOUND_KEY);
            capsLock = 1 - capsLock;
            break;
        case 5:
            ui->SoundPlay(VIUISOUND_KEY);
            parent->OnMessage(this, 0x103, id, value);
            break;
        case 6:
            done = Insert('\n');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 7:
            MoveCaretUp();
            break;
        case 8:
            MoveCaretDown();
            break;
        case 9:
            caretTime = VITimer::GetTime();
            SetCaretOffset(CaretOffset() - 1);
            break;
        case 10:
            caretTime = VITimer::GetTime();
            SetCaretOffset(CaretOffset() + 1);
            break;
        case 11:
            done = Insert('-');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 12:
            done = Insert('~');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 13:
            done = Insert(',');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 14:
            done = Insert('"');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 15:
            done = Insert('_');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        case 16:
            done = Insert('\'');
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        default:
            if (c[0] >= 'A' && c[0] <= 'Z') {
                if ((!upper && !shifted && !capsLock) || (capsLock == 1 && (upper == 1 || shifted == 1)))
                    c[0] += 32;
            }
            done = Insert(c[0]);
            UI()->SoundPlay(done ? VIUISOUND_KEY : VIUISOUND_NO);
            break;
        }
        break;
    }
    }
}
