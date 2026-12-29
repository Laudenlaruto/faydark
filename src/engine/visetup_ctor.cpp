// VISetup: the constructor. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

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

class VIDictionary {
public:
    VIDictionary();

    int unknown0[6];
};

class VISoundDevice {
public:
    VISoundDevice();

    int unknown0[1122];
};

class VIScene {
public:
    VIScene();

    int unknown0[4844];
};

class VIFont {
public:
    VIFont();

    int unknown0[4];
};

class VIUI {
public:
    VIUI();

    int unknown0[22];
};

class VIFader {
public:
    VIFader();

    int unknown0[8];
};

class VIPad {
public:
    VIPad();

    int unknown0[67];
};

class VIWindowManager {
public:
    VIWindowManager();

    int unknown0[33];
};

class VIWndSplash {
public:
    VIWndSplash();

    int unknown0[2418];
};

class VIWndPatcher {
public:
    VIWndPatcher();

    int unknown0[4780];
};

class VIWndDnas {
public:
    VIWndDnas();

    int unknown0[834];
};

class VIWndEula {
public:
    VIWndEula();

    int unknown0[2442];
};

class VIWndLegal {
public:
    VIWndLegal();

    int unknown0[1];
};

class VISetup : public VIRaster {
public:
    VISetup();

    VICollide collide;          // 0x04C60
    VICamera camera __attribute__((aligned(16)));   // 0x04E90
    VIDictionary dictionary;    // 0x05080
    VISoundDevice sound;        // 0x05098
    VIScene scene;              // 0x06220
    VIFont font;                // 0x0ADD0
    VIUI ui;                    // 0x0ADE0
    VIFader fader;              // 0x0AE38
    VIPad pad;                  // 0x0AE58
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
