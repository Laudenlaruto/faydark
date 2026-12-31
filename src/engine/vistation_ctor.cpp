// VIStation: the constructor. VIStation and the classes of the renderer are partial.
#define VIMATRIX44_CTOR
#include "viwndgenericrenderer.h"
#include "viwndeula.h"
#include "viwindowmanager.h"
#include "vikeyboard.h"
#include "visounddevice.h"
#include "vifader.h"
#include "vidictionary.h"

extern "C" int printf(const char *format, ...);

class VIRaster {
public:
    VIRaster();

    int unknown0[4888];
};

class VICollide {
public:
    VICollide();

    int unknown0[140];
};

struct VIFrustum {
    VIVect3 corners[8];         // 0x00
    VIPlane planes[6];          // 0x60
};

class VICamera {
public:
    float nearClip;             // 0x000
    float farClip;              // 0x004
    VIVect3 direction;          // 0x008
    float fov;                  // 0x014
    float aspect;               // 0x018
    VIVect3 location;           // 0x01C
    VIMatrix44 worldToView __attribute__((aligned(16)));    // 0x030
    VIMatrix44 viewToClip;      // 0x070
    VIMatrix44 viewToWorld;     // 0x0B0
    VIMatrix44 worldToClip;     // 0x0F0
    VIFrustum frustum;          // 0x130
};

class VIScene {
public:
    VIScene();

    int unknown0[4844];
};

class VIStation {
public:
    VIStation();

    int unknown0[388];
    VIRaster raster;            // 0x00610
    VICollide collide;          // 0x05270
    VICamera camera __attribute__((aligned(16)));   // 0x054A0
    VIDictionary dictionary;    // 0x05690
    VISoundDevice sound;        // 0x056A8
    VIScene scene __attribute__((aligned(16)));     // 0x06830
    VIFont font;                // 0x0B3E0
    VIUI ui;                    // 0x0B3F0
    VIFader fader;              // 0x0B448
    int running;                // 0x0B468
    VIPad pad;                  // 0x0B470
    VIKeyboard keyboard;        // 0x0B4D0
    VIConsolePad buttons;       // 0x0B6E8
    VIConsolePad lastButtons;   // 0x0B73C
    int unknownB790[2];
    VIWindowManager windows;    // 0x0B798
    VIWnd *current;             // 0x0B81C
    VIWndGenericRenderer renderer;  // 0x0B820
    VIWndEula eula;             // 0x15408
};

VIStation::VIStation()
{
    printf("VIStation::VIStation\n");
}
