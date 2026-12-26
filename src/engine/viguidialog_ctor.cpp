// VIGUIDialog constructor.

extern "C" void *memset(void *s, int c, unsigned int n);

class VIGUIPage {
public:
    VIGUIPage();

    char pad0[0x78];
    virtual void Update();
};

class VIUIWindow {
public:
    VIUIWindow();

    char pad[0x970];
} __attribute__((aligned(16)));

class VIGUIDialog : public VIGUIPage {
public:
    VIGUIDialog();
    virtual void Update();

    VIUIWindow mWindow;
    char mText[0x400];
    char padDF0[0xE00 - 0xDF0];
    int fE00;
    int fE04;
};

VIGUIDialog::VIGUIDialog()
{
    memset(mText, 0, sizeof(mText));
    fE00 = 0;
    fE04 = 0;
}
