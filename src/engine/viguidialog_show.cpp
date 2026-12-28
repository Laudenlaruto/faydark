// srs/VIGUIDialog: the message box's text. The classes are partial.

extern "C" {
void *memset(void *to, int value, unsigned int size);
char *strcpy(char *to, const char *from);
}

class VIString {
public:
    static unsigned short *strcpy16(unsigned short *to, unsigned int size, const unsigned short *from);
};

class VIUIWindow {
public:
    void SetTitle(const char *title);
    int CountLines(const unsigned short *text, int width);
    void Open(bool now);

    char pad[0x170];
};

class VIGUIDialog {
public:
    void SetText(const unsigned short *text, bool flag);
    void Show(const char *title, const char *sound);

    char pad0[0x80];
    VIUIWindow window;              // 0x080
    unsigned short text[0x400];     // 0x1F0
    char sound[0x400];              // 0x9F0
    int fDF0;
    int lines;                      // 0xDF4
    int fDF8;
    int fDFC;
    int fE00;
};

void VIGUIDialog::SetText(const unsigned short *newText, bool flag)
{
    if (newText) {
        memset(text, 0, sizeof(text));
        VIString::strcpy16(text, sizeof(text), newText);
        lines = window.CountLines(text, 320);
        fDF8 = 0;
    }
    fE00 = flag;
}

void VIGUIDialog::Show(const char *title, const char *newSound)
{
    if (title && *title)
        window.SetTitle(title);
    if (newSound)
        strcpy(sound, newSound);
    else
        memset(sound, 0, sizeof(sound));
    window.Open(false);
}
