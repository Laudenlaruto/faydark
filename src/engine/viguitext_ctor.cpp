// VIGUIText and what it is made of: the constructors, and the text itself. The classes are partial.

void *operator new(unsigned int size) throw();

extern "C" {
void *malloc(unsigned int size);
void free(void *p);
void *memset(void *p, int c, unsigned int size);
unsigned int strlen(const char *s);
char *strncpy(char *to, const char *from, unsigned int size);
}

class VIWndGenericRenderer;
class VIGUIDataStore;

struct VIColor32F {
    float r, g, b, a;
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

enum GUIType { GUITYPE_TEXT = 1 };

class VIGUIStringDataModel {
public:
    VIGUIStringDataModel();
    void SetString(const char *newText);

    char pad0[40];
    char *text;                 // 0x28
    int limit;                  // 0x2C: -1 for none
};

void VIGUIStringDataModel::SetString(const char *newText)
{
    if (newText) {
        int size = strlen(newText);
        if (limit != -1)
            size = limit < size ? limit : size;
        if (text) {
            free(text);
            text = 0;
        }
        text = (char *)malloc(size + 1);
        memset(text, 0, size + 1);
        if (text)
            strncpy(text, newText, size);
    }
}

class VIGUIObject {
public:
    VIGUIObject(const char *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store);

    char pad0[40];
    VIGUIStringDataModel *model;    // 0x028
    char pad2C[148 - 44];
    virtual ~VIGUIObject();         // vtable at 0x094
};

class VIGUIText : public VIGUIObject {
public:
    VIGUIText(const char *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store);
    VIGUIText(const char *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store);
    virtual ~VIGUIText();
    void SetTextColor(VIColor32F color);
    void SetRollColor(VIColor32F color);

    VIColor32F textColor;           // 0x098
    VIColor32F rollColor;           // 0x0A8
    int fB8;                        // 0x0B8
    int fBC;                        // 0x0BC
    int fC0;                        // 0x0C0
    int fC4;                        // 0x0C4
    int fC8;                        // 0x0C8
    VIGUIStringDataModel strings;   // 0x0CC
    int wide;                       // 0x0FC
    int f100;                       // 0x100
};

VIGUIText::VIGUIText(const char *name, VIWndGenericRenderer *renderer, VIGUIDataStore *store) : VIGUIObject(name, GUITYPE_TEXT, renderer, store)
{
    model = new VIGUIStringDataModel;
    SetTextColor(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
    SetRollColor(VIColor32F(0.0f, 0.0f, 200.0f, 1.0f));
    fC4 = -1;
    fC8 = 1;
    fB8 = 0;
    fBC = 0;
    fC0 = 0;
    wide = 0;
    f100 = 0;
}

VIGUIText::VIGUIText(const char *name, GUIType type, VIWndGenericRenderer *renderer, VIGUIDataStore *store) : VIGUIObject(name, type, renderer, store)
{
    model = new VIGUIStringDataModel;
    SetTextColor(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
    SetRollColor(VIColor32F(0.0f, 0.0f, 200.0f, 1.0f));
    fC4 = -1;
    fC8 = 1;
    fB8 = 0;
    fBC = 0;
    fC0 = 0;
    wide = 0;
    f100 = 0;
}
