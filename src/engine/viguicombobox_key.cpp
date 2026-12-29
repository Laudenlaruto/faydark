// VIGUIComboBox: looking up the choice that is shown, and its keys. The classes are partial.
#include "vicontainers.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
int strcmp(const char *a, const char *b);
}

enum { KEY_SELECT = 134, KEY_CANCEL = 135, KEY_UP = 138, KEY_DOWN = 139 };

class VIGUIStringDataModel {
public:
    void SetString(const char *text);
    char *GetString();
};

class VIWndGenericRenderer {
public:
    void ActionOccured(const char *action);
};

class VIGUIText {
public:
    VIGUIStringDataModel *GetStringDataModel();

    char name[36];              // 0x000
    VIWndGenericRenderer *renderer; // 0x024
    int unknown28[55];
};

class VIGUIComboBox : public VIGUIText {
public:
    int OnKeyDown(int key);
    void UpdateSelectedIndex();
    void SetValue(int index);
    void ModifySelection(int by);

    VIList<char *> items;       // 0x104
    int selection;              // 0x110
    int top;                    // 0x114
    int open;                   // 0x118
    int popupWidth;             // 0x11C
    int popupHeight;            // 0x120
    int rows;                   // 0x124
    int hideChoice;             // 0x128
    char *action;               // 0x12C
};

// Retail has these two after the others, where the compiler puts inline functions.
inline void VIGUIComboBox::ModifySelection(int by)
{
    int wanted = selection + by;
    int first = top;
    int bottom = first + rows - 1;
    if (wanted >= 0 && wanted < items.Size()) {
        selection += by;
        if (selection < first)
            top -= first - selection;
        else if (bottom < selection)
            top += selection - bottom;
    }
    char text[256];
    sprintf(text, "ModifyComboSelection:%s", name);
    renderer->ActionOccured(text);
}

inline void VIGUIComboBox::SetValue(int index)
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

void VIGUIComboBox::UpdateSelectedIndex()
{
    VIGUIStringDataModel *strings = GetStringDataModel();
    if (strings) {
        char *shown = strings->GetString();
        if (shown) {
            int n = 0;
            for (int i = items.Begin(); i != items.End(); i = items.Next(i)) {
                char *text = ((VIList<char *>::Node *)i)->item;
                if (text && !strcmp(text, shown)) {
                    selection = n;
                    ModifySelection(0);
                    return;
                }
                n++;
            }
        }
    }
}

int VIGUIComboBox::OnKeyDown(int key)
{
    if (!renderer)
        return 0;
    if (hideChoice) {
        if (key == KEY_UP) {
            ModifySelection(-1);
            return 1;
        }
        if (key == KEY_DOWN) {
            ModifySelection(1);
            return 1;
        }
        if (key == KEY_SELECT) {
            SetValue(selection);
            renderer->ActionOccured(action);
            return 1;
        }
        return 0;
    }
    if (open) {
        if (key == KEY_UP)
            ModifySelection(-1);
        else if (key == KEY_DOWN)
            ModifySelection(1);
        else if (key == KEY_SELECT) {
            SetValue(selection);
            open = 0;
        } else if (key == KEY_CANCEL)
            open = 0;
        return 1;
    }
    if (key == KEY_SELECT) {
        UpdateSelectedIndex();
        open ^= 1;
    }
    return open;
}
