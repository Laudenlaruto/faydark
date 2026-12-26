// srs/VIWndEdit.

class VITimer {
public:
    static long GetTime();
};

class VIWndEdit {
public:
    int Next();
    int Prev();
    int CaretOffset();
    int SetCaretOffset(int offset);
    char unknown0[0x1A0];
    long blink;
};

int VIWndEdit::Next()
{
    blink = VITimer::GetTime();
    return SetCaretOffset(CaretOffset() + 1);
}

int VIWndEdit::Prev()
{
    blink = VITimer::GetTime();
    return SetCaretOffset(CaretOffset() - 1);
}
