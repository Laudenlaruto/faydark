// VINameSprite: the names that are drawn after everything else. Their constructors run before main(). The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
};

class VIRectI {
public:
    VIRectI() { min.Set(0, 0); max.Set(0, 0); }

    VIVect2I min, max;
};

class VINameSprite {
public:
    struct NameDefer {
        int font;               // 0x00
        char name[36];          // 0x04
        VIColor32F color;       // 0x28
        VIRectI rect;           // 0x38
        VIMatrix44 matrix __attribute__((aligned(16)));    // 0x50
    };

    static int NumNameDefers;
    static NameDefer NameDefers[24];
};

int VINameSprite::NumNameDefers = 0;
VINameSprite::NameDefer VINameSprite::NameDefers[24];
