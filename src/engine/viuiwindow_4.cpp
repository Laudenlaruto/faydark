// srs/VIUIWindow.

class VIString {
public:
    static void str16to8(char *dest, unsigned int size, const unsigned short *source);
};

class VIUIWindow {
public:
    void SetTitle(const unsigned short *title);
    char unknown0[0x18];
    int f18;
    int titleHeight;
    char unknown20[0x30 - 0x20];
    char title[0x100];
};

void VIUIWindow::SetTitle(const unsigned short *text)
{
    int height = text ? 24 : 18;
    f18 = f18 - titleHeight * 2 + height * 2;
    titleHeight = height;
    VIString::str16to8(title, sizeof(title), text);
}
