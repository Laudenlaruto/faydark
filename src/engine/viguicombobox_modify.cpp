// VIGUIComboBox: ModifySelection. The classes are partial.
#include "vicontainers.h"

extern "C" int sprintf(char *text, const char *format, ...);

class VIWndGenericRenderer {
public:
    void ActionOccured(const char *action);
};

class VIGUIComboBox {
public:
    void ModifySelection(int by);

    char name[36];              // 0x000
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
