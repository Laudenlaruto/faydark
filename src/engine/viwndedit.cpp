// Small accessors of srs/VIWndEdit. The classes are partial: only the members these functions touch.

class VIString {
public:
    static int str8to16(unsigned short *out, unsigned int size, const char *in);
    static unsigned short *strcpy16(unsigned short *out, unsigned int size, const unsigned short *in);
    static int strlen16(const unsigned short *s);
};

class VIWndEdit {
public:
    void SetText(const unsigned short *a0);
    void SetText(const char *a0);
    void SetCaretOffset(int a0);
    void SetDisplayRows(int a0);
    int IsCrEnabled();
    void EnableSp(int a0);
    int IsSpEnabled();
    int CaretOffset();
    void ClearParams();

    char pad0[0x24 - 0x0];
    int f24;
    int f28;
    char pad2C[0x188 - 0x2C];
    int f188;
    char pad18C[0x194 - 0x18C];
    int f194;
    char pad198[0x1A8 - 0x198];
    unsigned short *text;
    int textSize;
    char pad1B0[0x1B8 - 0x1B0];
    int f1B8;
    int f1BC;
};

void VIWndEdit::SetDisplayRows(int a0)
{
    f188 = a0;
}

int VIWndEdit::IsCrEnabled()
{
    return f1B8;
}

void VIWndEdit::EnableSp(int a0)
{
    f1BC = a0;
}

int VIWndEdit::IsSpEnabled()
{
    return f1BC;
}

int VIWndEdit::CaretOffset()
{
    return f194;
}

void VIWndEdit::ClearParams()
{
    f24 = 0;
    f28 = 0;
}

void VIWndEdit::SetText(const unsigned short *a0)
{
    VIString::strcpy16(text, textSize * 2, a0);
    SetCaretOffset(VIString::strlen16(text));
}

void VIWndEdit::SetText(const char *a0)
{
    VIString::str8to16(text, textSize * 2, a0);
    SetCaretOffset(VIString::strlen16(text));
}
