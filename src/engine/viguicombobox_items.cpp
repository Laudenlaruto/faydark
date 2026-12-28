// VIGUIComboBox: the constructor, and Clear. The classes are partial.
#include "vicontainers.h"

extern "C" void free(void *p);

class VIWndGenericRenderer;
class VIGUIDataStore;
enum GUIType { GUITYPE_COMBOBOX = 5 };

class VIGUIObject {
public:
    char pad0[148];
    virtual ~VIGUIObject();     // vtable at 0x94
};

class VIGUIText : public VIGUIObject {
public:
    VIGUIText(const char *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store);

    virtual ~VIGUIText();

    char pad98[260 - 152];
};

class VIGUIComboBox : public VIGUIText {
public:
    VIGUIComboBox(const char *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store, bool editable);
    virtual ~VIGUIComboBox();
    void Clear();

    VIList<char *> items;       // 0x104
    int f110;                   // 0x110
    int f114;                   // 0x114
    int f118;                   // 0x118
    int f11C;                   // 0x11C
    int f120;                   // 0x120
    int f124;                   // 0x124
    int f128;                   // 0x128
    int f12C;                   // 0x12C
};

VIGUIComboBox::VIGUIComboBox(const char *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store, bool editable)
    : VIGUIText(name, GUITYPE_COMBOBOX, renderer, store)
{
    f128 = editable;
    f124 = 1;
    f11C = -1;
    f120 = 75;
    f12C = 0;
    f110 = 0;
    f114 = 0;
    f118 = editable;
}

void VIGUIComboBox::Clear()
{
    for (int i = items.Begin(); i != items.End();) {
        char *item = ((VIList<char *>::Node *)i)->item;
        int next = items.Erase(i);
        if (item)
            free(item);
        i = next;
    }
    items.Clear();
    f110 = -1;
}
