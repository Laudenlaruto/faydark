// VIGUIComboBox: ModifySelection, UpdateSelectedIndex. The classes are partial.
#include "vicontainers.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
int strcmp(const char *a, const char *b);
}

class VIGUIStringDataModel {
public:
    char *GetString();
};

class VIGUIText {
public:
    VIGUIStringDataModel *GetStringDataModel();

    char name[36];              // 0x000
};

class VIWndGenericRenderer {
public:
    void ActionOccured(const char *action);
};

class VIGUIComboBox : public VIGUIText {
public:
    void UpdateSelectedIndex();
    void ModifySelection(int by);

    VIWndGenericRenderer *renderer; // 0x024
    char pad28[260 - 40];
    VIList<char *> items;       // 0x104
    int selection;              // 0x110
    int top;                    // 0x114
    char pad118[292 - 280];
    int rows;                   // 0x124
};

void VIGUIComboBox::ModifySelection(int by)
{
    int first = top;
    int wanted = selection + by;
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

// Selects the option that the model names.
void VIGUIComboBox::UpdateSelectedIndex()
{
    VIGUIStringDataModel *model = GetStringDataModel();
    if (!model)
        return;
    char *text = model->GetString();
    if (!text)
        return;
    int index = 0;
    for (int i = items.Begin(); i != items.End(); i = items.Next(i), index++) {
        char *item = ((VIList<char *>::Node *)i)->item;
        if (item && strcmp(item, text) == 0) {
            selection = index;
            ModifySelection(0);
            return;
        }
    }
}
