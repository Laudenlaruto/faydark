// VIWndGenericRenderer: going back a page, the text field, and checking what the player wrote. The classes are partial.
#include "vicontainers.h"

extern "C" {
char *__wrap_strdup(const char *s);
void free(void *p);
char *strtok(char *s, const char *separators);
char *strstr(const char *s, const char *wanted);
int atoi(const char *s);
int printf(const char *format, ...);
float sinf(float x);
}

struct VIColor32F { float r, g, b, a; };

class VIVect2I {
public:
    VIVect2I(int ax, int ay) { x = ax; y = ay; }
    VIVect2I(const VIVect2I &v) { x = v.x; y = v.y; }

    int x, y;
};

enum VIUITexId {};
enum VIAlphaBlendMode {};
class VIStation;

class VITimer {
public:
    static long GetTime();
};

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int unknown[4];
};

class VIUI {
public:
    int BlitEx(VIUITexId texture, VIVect2I at, VIAlphaBlendMode mode, float alpha, unsigned int flags);

    VIStringTable strings;      // 0x00
    int f10[8];
    int language;               // 0x30
};

class VIWnd {
public:
    VIStation *GetAppPtr();
    void SetFocus(VIWnd *wnd, bool now);
    void AddChild(VIWnd *wnd);

    static VIUI *mUI;

    int unknown0[7];
    int visible;                // 0x1C
    int f20;
};

class VIWndEdit : public VIWnd {
public:
    void OnKeyUp(int key);
    void SetCenter(const VIVect2I &center);
    void SetMaxTextLen(int length);
    void SetTitle(const unsigned short *text);
    void SetDisplayRows(int rows);
    void SetText(const unsigned short *text);

    char pad24[396 - 36];
    int f18C;                   // 0x18C
    char pad190[448 - 400];
};

class VIStation {
public:
    void StopEula();

    char pad0[0xB798];
    VIWnd desktop;              // 0xB798
    char padB7BC[0xB81C - 0xB7BC];
    VIWnd *focus;               // 0xB81C
};

class VIGUIPageLayout {
public:
    char pad0[120];
};

class VIGUIPage : public VIGUIPageLayout {
public:
    virtual ~VIGUIPage();       // vtable at 0x78
    virtual void OnKeyUp(int key);
    void SetLabelTextColor(const char *name, VIColor32F color);
};

class VIGUIDialog : public VIGUIPage {
public:
    int IsOpen();
    void SetText(const unsigned short *text, bool flag);
    void Show(const unsigned short *title, const char *action);
};

class VIWndGenericRenderer : public VIWnd {
public:
    void GoBack();
    void ForceDisconnect();
    void ParseHostsBuffer(const char *buffer);
    int ValidateString(VIGUIPage *page, const char *text, const char *label, VIColor32F color);
    void OnKeyUp(int key);
    void DrawTick(VIUI *ui, VIVect2I at);
    int BeginEdit(VIWnd *owner, const unsigned short *title, const unsigned short *text, int length, int secret);

    VIWnd *child;               // 0x024
    VIList<VIGUIPage *> pages;  // 0x028
    VIGUIPage *page;            // 0x034
    VIGUIDialog *dialog;        // 0x038
    char pad3C[1400 - 60];
    int busy;                   // 0x578
    char pad57C[1420 - 1404];
    VIWnd *editOwner;           // 0x58C
    VIWndEdit edit;             // 0x590
    long tickStart;             // 0x750
};

void VIWndGenericRenderer::GoBack()
{
    if (pages.Size() >= 2 && page) {
        int i = pages.Begin();
        if (i != pages.End()) {
            i = pages.Erase(i);
            delete page;
            if (i == pages.End())
                page = 0;
            else
                page = ((VIList<VIGUIPage *>::Node *)i)->item;
        }
    }
}

static int IsAddressCharacter(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')
        return 1;
    return 0;
}

#ifdef NONMATCHING
// 41/62: retail extends the character's sign again for every comparison.
// 0: good, 1: a bad character, 2: no @, 3: no dot, 4: a dot at the end.
int ValidateEmailAddress(const char *address)
{
    if (!*address)
        return 0;
    int at = 0;
    int dot = 0;
    for (char c = *address; c; c = *++address) {
        if (!IsAddressCharacter(c) && c != '.' && c != '-' && c != '+' && c != '@')
            return 1;
        if (c == '@')
            at = 1;
        if (c == '.') {
            if (address[1] == 0)
                return 4;
            dot = 1;
        }
    }
    if (!at)
        return 2;
    if (!dot)
        return 3;
    return 0;
}
#endif

void VIWndGenericRenderer::ForceDisconnect()
{
    VIStation *station = GetAppPtr();
    station->StopEula();
    child->visible = 0;
    station->focus = this;
    station->desktop.SetFocus(this, true);
    printf("Network disconnected\n");
    dialog->SetText(mUI->strings.GetString(1395, mUI->language), false);
    dialog->Show(mUI->strings.GetString(1306, mUI->language), "DisconnectConfirmed");
}

// Lines of a name, a colon and a port; # starts a comment.
void VIWndGenericRenderer::ParseHostsBuffer(const char *buffer)
{
    if (buffer) {
        char *copy = __wrap_strdup(buffer);
        if (copy) {
            for (char *line = strtok(copy, "\r\n"); line; line = strtok(0, "\r\n")) {
                if (*line == '#')
                    continue;
                char *colon = strstr(line, ":");
                if (!colon)
                    break;
                *colon = 0;
                int port = atoi(colon + 1);
                if (port > 0)
                    printf("Adding %s:%i\n", line, port);
            }
            free(copy);
        }
    }
}

static int IsLetter(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        return 1;
    return 0;
}

static int IsDigit(char c)
{
    return c >= '0' && c <= '9';
}

#ifdef NONMATCHING
// 54/55: the last branch is a likely one in retail.
// At least a letter or a digit; the label takes the color otherwise.
int VIWndGenericRenderer::ValidateString(VIGUIPage *page, const char *text, const char *label, VIColor32F color)
{
    if (page && text) {
        int letters = 0;
        int digits = 0;
        for (int i = 0; text[i]; i++) {
            if (IsLetter(text[i]))
                letters++;
            else if (IsDigit(text[i]))
                digits++;
        }
        if (letters || digits)
            return 1;
        if (!label)
            return 0;
        page->SetLabelTextColor(label, color);
    }
    return 0;
}
#endif

void VIWndGenericRenderer::OnKeyUp(int key)
{
    if (busy)
        return;
    if (!page)
        return;
    if (dialog && dialog->IsOpen())
        dialog->OnKeyUp(key);
    else if (editOwner)
        edit.OnKeyUp(key);
    else
        page->OnKeyUp(key);
}

void VIWndGenericRenderer::DrawTick(VIUI *ui, VIVect2I at)
{
    float phase = (VITimer::GetTime() - tickStart) * 0.01f;
    if (phase > 6.2831853f)
        phase -= 6.2831853f;
    ui->BlitEx((VIUITexId)89, at, (VIAlphaBlendMode)3, sinf(phase + 1.5707963f) * 0.5f + 0.5f, 0);
}

int VIWndGenericRenderer::BeginEdit(VIWnd *owner, const unsigned short *title, const unsigned short *text, int length, int secret)
{
    VIWndEdit *field = &edit;
    if (editOwner)
        return -1;
    editOwner = owner;
    owner->AddChild(field);
    field->SetCenter(VIVect2I(320, 224));
    field->SetMaxTextLen(length);
    field->SetTitle(title);
    field->SetDisplayRows(1);
    field->SetText(text);
    field->f18C = secret != 0;
    field->visible = 1;
    return 0;
}
