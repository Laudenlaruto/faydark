// VIGUIDialog::SetText.

class VIString {
public:
    static void str8to16(unsigned short *out, unsigned int size, const char *in);
};

class VIUIWindow {
public:
    int CountLines(const unsigned short *text, int width);

    char pad[0x170];
};

class VIGUIDialog {
public:
    void SetText(const char *text, bool flag);

    char pad0[0x80];
    VIUIWindow mWindow;
    unsigned short mText[0x400];
    char pad9F0[0xDF4 - 0x9F0];
    int mLines;
    int mScroll;
    int fDFC;
    int fE00;
};

void VIGUIDialog::SetText(const char *text, bool flag)
{
    if (text) {
        VIString::str8to16(mText, 0x800, text);
        mLines = mWindow.CountLines(mText, 0x140);
        mScroll = 0;
    }
    fE00 = flag;
}
