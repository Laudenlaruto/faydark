// VIGUIObject::Initialize. The class is partial.
#include "vimath.h"

extern "C" void *memset(void *p, int c, unsigned int size);

struct VIColor32F {
    float r, g, b, a;
};

enum GUIType {};
class VIGUIDataStore;
class VIWndGenericRenderer;

class VIGUIObject {
public:
    void Initialize();
    void SetSize(short newWidth, short newHeight) { width = newWidth; height = newHeight; }
    void SetButtonPosition(short newX, short newY) { buttonX = newX; buttonY = newY; }
    void SetImageOffset(short newX, short newY) { imageX = newX; imageY = newY; }
    void SetAlpha(float newAlpha) { alpha = newAlpha; }
    void SetPosition(short newX, short newY) { x = newX; left = newX; y = newY; }

    char name[32];              // 0x00
    GUIType type;               // 0x20
    VIWndGenericRenderer *renderer; // 0x24
    void *model;                // 0x28
    VIGUIDataStore *store;      // 0x2C
    short x;                    // 0x30
    short y;                    // 0x32
    short f34;
    short left;                 // 0x36
    short f38;
    short width;                // 0x3A
    short height;               // 0x3C
    int f40;
    int f44;
    int f48;
    char f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    short buttonX;              // 0x68
    short buttonY;              // 0x6A
    short imageX;               // 0x6C
    short imageY;               // 0x6E
    float alpha;                // 0x70
    float f74;
    float fullAlpha;            // 0x78
    float f7C;
    float f80;
    VIColor32F background;      // 0x84
    virtual ~VIGUIObject();     // vtable at 0x94
};

void VIGUIObject::Initialize()
{
    memset(name, 0, 31);
    type = (GUIType)0;
    renderer = 0;
    model = 0;
    store = 0;
    SetPosition(0, 0);
    f34 = 0;
    f38 = 0;
    buttonY = buttonX = -1;
    f40 = 0;
    f4C = 0;
    f64 = 0;
    f50 = 0;
    f54 = 0;
    f58 = 0;
    f5C = 0;
    f60 = 0;
    f44 = -1;
    f48 = 0;
    SetSize(-1, -1);
    SetImageOffset(0, 0);
    SetAlpha(1.0f);
    f74 = 1.0f;
    fullAlpha = 1.0f;
    f7C = 1.0f;
    f80 = 0.01f;
    memset(&background, 0, sizeof(background));
}
