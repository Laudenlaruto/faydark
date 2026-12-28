// VIGUIText, VIGUIButton and VIGUIComboBox: what the player does with them. The classes are partial.
#include "vicontainers.h"

extern "C" {
char *__wrap_strdup(const char *s);
void *malloc(unsigned int size);
unsigned int strlen(const char *s);
char *strcpy(char *to, const char *from);
int sprintf(char *text, const char *format, ...);
}

class VIRaster;
class VIDictionary;
enum VIUISoundId {};

class VIString {
public:
    static char *str16to8(char *to, unsigned int size, const unsigned short *from);
};

class VIFont {
public:
    int GetStringWidth(VIRaster *raster, VIDictionary *dictionary, const char *text);

    int unknown;
};

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);

    char pad0[56];
    VIFont font;                // 0x38
    char pad3C[72 - 60];
    VIRaster *raster;           // 0x48
    int f4C;
    VIDictionary *dictionary;   // 0x50
};

class VIWnd {
public:
    class VIStation *GetAppPtr();
    void SetFocus(VIWnd *wnd, bool now);

    char pad0[36];
};

class VIWndEdit : public VIWnd {
public:
    char pad24[424 - 36];
    unsigned short *text;       // 0x1A8
};

class VIWndGenericRenderer : public VIWnd {
public:
    void AddPage(const char *name);
    void ActionOccured(const char *action);

    VIWnd *edit;                // 0x24
};

class VIStation {
public:
    char pad0[0xB3F0];
    VIUI ui;                    // 0xB3F0
    char padB444[0xB798 - 0xB444];
    VIWnd desktop;              // 0xB798
    char padB7BC[0xB81C - 0xB7BC];
    VIWnd *focus;               // 0xB81C
};

class VIGUIStringDataModel {
public:
    void SetString(const char *text);
};

class VIGUIText {
public:
    VIGUIStringDataModel *GetStringDataModel();
    char *GetFittedString(const char *string, int width);

    char name[36];              // 0x000
    VIWndGenericRenderer *renderer; // 0x024
    VIGUIStringDataModel *model;    // 0x028
    char pad2C[260 - 44];
};

class VIGUIButton : public VIGUIText {
public:
    int OnKeyDown(int key);

    char *nextPage;             // 0x104
    char *action;               // 0x108
};

class VIGUIComboBox : public VIGUIText {
public:
    void SetValue(int index);

    VIList<char *> items;       // 0x104
    int selection;              // 0x110
};

int VIGUIButton::OnKeyDown(int key)
{
    if (!renderer)
        return 0;
    VIStation *station = renderer->GetAppPtr();
    VIUI *ui = &station->ui;
    if (!station)
        return 0;
    if (key == 134) {
        if (nextPage) {
            ui->SoundPlay((VIUISoundId)13);
            renderer->AddPage(nextPage);
        }
        if (action) {
            ui->SoundPlay((VIUISoundId)13);
            renderer->ActionOccured(action);
        }
    }
    return 0;
}

void VIGUIComboBox::SetValue(int index)
{
    VIGUIStringDataModel *strings = GetStringDataModel();
    if (strings) {
        int n = 0;
        for (int i = items.Begin(); i != items.End(); i = items.Next(i)) {
            if (n == index) {
                char *text = ((VIList<char *>::Node *)i)->item;
                if (text) {
                    selection = n;
                    strings->SetString(text);
                }
                return;
            }
            n++;
        }
    }
}

// A copy of the string, without the characters at its end that do not fit.
char *VIGUIText::GetFittedString(const char *string, int width)
{
    if (!string)
        return 0;
    if (width < 0)
        return __wrap_strdup(string);
    if (!renderer)
        return 0;
    VIStation *station = renderer->GetAppPtr();
    if (!station)
        return 0;
    VIUI *ui = &station->ui;
    int length = strlen(string);
    int cut = 0;
    char *copy = (char *)malloc(length + 1);
    strcpy(copy, string);
    while (width < ui->font.GetStringWidth(ui->raster, ui->dictionary, copy) && cut < length) {
        copy[length - cut] = 0;
        cut++;
    }
    return copy;
}
