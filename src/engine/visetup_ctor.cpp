// VISetup: the constructor. The classes of the renderer are partial.
#define VIMATRIX44_CTOR
#include "viwndsplash.h"
#include "viwndpatcher.h"
#include "viwnddnas.h"
#include "viwndeula.h"
#include "viwndlegal.h"
#include "viwindowmanager.h"
#include "visounddevice.h"
#include "vifader.h"
#include "vidictionary.h"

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

class VISetup : public VIRaster {
public:
    VISetup();

    VICollide collide;          // 0x04C60
    VICamera camera __attribute__((aligned(16)));   // 0x04E90
    VIDictionary dictionary;    // 0x05080
    VISoundDevice sound;        // 0x05098
    VIScene scene __attribute__((aligned(16)));     // 0x06220
    VIFont font;                // 0x0ADD0
    VIUI ui;                    // 0x0ADE0
    VIFader fader;              // 0x0AE38
    VIPad pad;                  // 0x0AE58
    VIConsolePad now;           // 0x0AEB8
    VIConsolePad before;        // 0x0AF0C
    int unknownAF60;
    VIWindowManager windows;    // 0x0AF64
    VIWndSplash splash;         // 0x0AFE8
    VIWndPatcher patcher;       // 0x0D5B0
    VIWndDnas dnas;             // 0x12060
    VIWndEula eula;             // 0x12D68
    VIWndLegal legal;           // 0x15390
};

VISetup::VISetup()
{
}
