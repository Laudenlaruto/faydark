// srs/VIStation: showing the licence, fading out, and the message box. The class is partial.

class VIWnd {
public:
    void AddChild(VIWnd *child);
    void SetFocus(VIWnd *child, bool on);

    char pad0[0x1C];
    int shown;                  // 0x1C
    char pad20[0x38 - 0x20];
};

class VIFader {
public:
    void Begin(float from, float to);
};

class VIGUIDialog {
public:
    void Show(const char *title, const char *text);
    void SetText(const unsigned short *text, bool flag);
};

class VIStation {
public:
    void DoEula();
    void End();
    void ConsolePrint(const unsigned short *text);

    char pad0[0xB448];
    VIFader fader;              // 0xB448
    char padB449[0xB468 - 0xB449];
    int running;                // 0xB468
    char padB46C[0xB798 - 0xB46C];
    VIWnd root;                 // 0xB798
    char padB7D0[0xB81C - 0xB7D0];
    VIWnd *active;              // 0xB81C
    VIWnd desktop;              // 0xB820
    VIGUIDialog *dialog;        // 0xB858
    char padB85C[0x15408 - 0xB85C];
    VIWnd eula;                 // 0x15408
};

void VIStation::DoEula()
{
    VIWnd *window = &eula;
    desktop.AddChild(window);
    active = window;
    window->shown = 1;
    root.SetFocus(window, true);
}

#ifdef NONMATCHING
// 14/16 aligned.
void VIStation::End()
{
    running = 0;
    fader.Begin(1.0f, 0.5f);
}
#endif

void VIStation::ConsolePrint(const unsigned short *text)
{
    VIGUIDialog *box = dialog;
    if (box) {
        box->Show("Message", 0);
        box->SetText(text, false);
    }
}
