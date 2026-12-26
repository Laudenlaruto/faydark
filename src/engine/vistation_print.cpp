// srs/VIStation: printing to the console dialog.

extern const char D_011C3C20[]; // "Message"

class VIGUIDialog {
public:
    void Show(const char *a, const char *b);
    void SetText(const char *text, bool append);
};

class VIStation {
public:
    void ConsolePrint(const char *text);

    char pad0[0xB858];
    VIGUIDialog *console;           // 0xB858
};

void VIStation::ConsolePrint(const char *text)
{
    VIGUIDialog *dialog = console;
    if (dialog) {
        dialog->Show(D_011C3C20, 0);
        dialog->SetText(text, false);
    }
}
