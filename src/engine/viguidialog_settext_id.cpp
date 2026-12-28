// VIGUIDialog: SetText with a string of the string table. The classes are partial.

extern "C" void *memset(void *p, int c, unsigned int size);

class VIString {
public:
    static unsigned short *strcpy16(unsigned short *to, unsigned int size, const unsigned short *from);
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown[4];
};

class VIUI {
public:
    VIStringTable strings;      // 0x00
    int f10[8];
    int language;               // 0x30
};

class VIStation {
public:
    char pad0[0xB3F0];
    VIUI ui;                    // 0xB3F0
};

class VIWnd {
public:
    VIStation *GetAppPtr();
};

class VIUIWindow {
public:
    int CountLines(const unsigned short *text, int width);

    char pad0[0x170];
};

class VIGUIDialog {
public:
    void SetText(int id, bool flag);

    char pad0[100];
    VIWnd *renderer;            // 0x064
    char pad68[128 - 104];
    VIUIWindow window;          // 0x080
    unsigned short text[1024];  // 0x1F0
    char pad9F0[0xDF4 - 0x9F0];
    int lines;                  // 0xDF4
    int scroll;                 // 0xDF8
    int fDFC;
    int fE00;
};

void VIGUIDialog::SetText(int id, bool flag)
{
    VIStation *station = renderer->GetAppPtr();
    VIUI *ui = &station->ui;
    if (station) {
        const unsigned short *string = ui->strings.GetString(id, ui->language);
        if (string) {
            memset(text, 0, sizeof(text));
            VIString::strcpy16(text, sizeof(text), string);
            lines = window.CountLines(text, 320);
            scroll = 0;
        }
        fE00 = flag;
    }
}
