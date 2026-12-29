// VIGUIText: a text that opens the field to edit it, and takes what was typed there. The classes are partial.

extern "C" int sprintf(char *to, const char *format, ...);

class VIString {
public:
    static char *str16to8(char *to, unsigned int size, const unsigned short *from);
};

class VIApp;

class VIWnd {
public:
    VIApp *GetAppPtr();
    void SetFocus(VIWnd *wnd, bool focus);

    int unknown0[7];
    int visible;                // 0x1C
    int unknown20;
};

class VIWndEdit : public VIWnd {
public:
    void SetMaxTextLen(int length);
    void SetTitle(const char *text);
    void SetText(const char *text);

    int unknown24[90];
    int password;               // 0x18C
    int unknown190[6];
    unsigned short *text;       // 0x1A8
};

class VIWindowManager : public VIWnd {
public:
    int unknown24[24];
};

class VIApp {
public:
    void Focus(VIWnd *wnd)
    {
        focused = wnd;
        windows.SetFocus(wnd, true);
    }

    char pad0[0xB798];
    VIWindowManager windows;    // 0xB798
    VIWnd *focused;             // 0xB81C
};

class VIWndGenericRenderer : public VIWnd {
public:
    void ActionOccured(const char *action);

    VIWndEdit *edit;            // 0x24
};

class VIGUIStringDataModel {
public:
    const char *GetString();
    void SetString(const char *text);

    int unknown;
};

class VIGUIText {
public:
    int OnKeyDown(int key);
    int HandleEvent(VIWnd *from, int message, int value, int extra);

    char name[36];              // 0x00
    VIWndGenericRenderer *renderer; // 0x24
    VIGUIStringDataModel *model;    // 0x28
    int unknown2C[37];
    int password;               // 0xC0
    int maxChars;               // 0xC4
    int unknownC8;
    VIGUIStringDataModel label; // 0xCC
};

int VIGUIText::OnKeyDown(int key)
{
    if (!renderer)
        return 0;
    VIApp *app = renderer->GetAppPtr();
    if (!app)
        return 0;
    if (key == 13 || key == 134) {
        VIWndEdit *edit = renderer->edit;
        if (!edit)
            return 0;
        if (!model)
            return 0;
        const char *text = model->GetString();
        if (password)
            edit->password = 1;
        else
            edit->password = 0;
        if (maxChars > 0)
            edit->SetMaxTextLen(maxChars);
        else
            edit->SetMaxTextLen(128);
        const char *title = label.GetString();
        if (title && *title)
            edit->SetTitle(title);
        else
            edit->SetTitle("");
        if (text)
            edit->SetText(text);
        app->Focus(edit);
        edit->visible = 1;
    }
    return 0;
}

int VIGUIText::HandleEvent(VIWnd *from, int message, int value, int extra)
{
    if (!renderer)
        return 0;
    VIApp *app = renderer->GetAppPtr();
    if (!app)
        return 0;
    VIWndEdit *edit = renderer->edit;
    if (!edit)
        return 0;
    VIGUIStringDataModel *strings = model;
    if (!strings)
        return 0;
    switch (message) {
    case 260:
        if (from == edit && edit) {
            edit->visible = 0;
            app->Focus(renderer);
        }
        break;
    case 259: {
        char text[1024];
        char action[256];
        edit->visible = 0;
        VIString::str16to8(text, sizeof(text), edit->text);
        strings->SetString(text);
        app->Focus(renderer);
        sprintf(action, "EditAccept:%s", name);
        renderer->ActionOccured(action);
        break;
    }
    }
    return 1;
}
