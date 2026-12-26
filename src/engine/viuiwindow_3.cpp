// srs/VIUIWindow.

extern "C" char *strcpy(char *dest, const char *source);

class VIUIWindow {
public:
    void SetTitle(const char *title);
    char unknown0[0x18];
    int f18;
    int titleHeight;
    char unknown20[0x30 - 0x20];
    char title[1];
};

void VIUIWindow::SetTitle(const char *text)
{
    int height = text ? 24 : 18;
    f18 = f18 - titleHeight * 2 + height * 2;
    titleHeight = height;
    strcpy(title, text);
}
