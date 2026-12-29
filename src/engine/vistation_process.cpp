// VIStation::Process: one picture of the game's menus. The classes are partial.
#define VIVECT3_COPY
#include "vimath.h"

extern "C" char *strcpy(char *to, const char *from);

class VITimer {
public:
    static long GetTime();
};

class VIRaster {
public:
    int BeginScene();
    int EndScene();

    char unknown0[0x4C60];
};

class VICamera {
public:
    int Init(VIRaster &raster, const VIVect3 &place, const VIVect3 &direction, float angle, float ratio, float nearest, float farthest);
    int operator()(VIVect3 &direction, VIVect3 &place);

    char unknown0[0x1F0];
};

class VISoundDevice {
public:
    int Process();

    char unknown0[0x1188];
};

class VIScene {
public:
    int SetTime(long time);
    int Render(VICamera &camera);

    char unknown0[0xB448 - 0x6830];
};

class VIFader {
public:
    int Update();
    float Amount() const { return amount; }

    int unknown0[2];
    float amount;               // 0x08
    int unknownC[5];
};

struct VIConsolePad {
    int data[21];
};

class VIPad {
public:
    int Read(VIConsolePad &pad);

    char unknown0[0x60];
};

class VIWnd {
public:
    void SetFocus(VIWnd *child, bool now);
    void RemoveChild(VIWnd *child);
    int IsVisible() const { return visible; }
    void Hide() { visible = 0; }

    int unknown0[7];
    int visible;                // 0x1C
    int unknown20;
};

class VIWindowManager : public VIWnd {
public:
    void Update();

    char unknown24[0x84 - 0x24];
    VIWnd *root;                // 0x84
};

class VIWndGenericRenderer : public VIWnd {
public:
    const char *User() const { return user; }
    const char *Password() const { return password; }
    int Result() const { return result; }

    char unknown24[0x444 - 0x24];
    char user[0x40];            // 0x444
    char password[0x40];        // 0x484
    char unknown4C4[0x578 - 0x4C4];
    int result;                 // 0x578
    char unknown57C[0x15408 - 0xBD9C];
};

class VIStation {
public:
    int Process();

    int mode;                   // 0x00000
    char host[0x400];           // 0x00004
    char user[0x100];           // 0x00404
    char password[0x100];       // 0x00504
    int unknown604[3];
    VIRaster raster;            // 0x00610
    char unknown5270[0x54A0 - 0x5270];
    VICamera camera;            // 0x054A0
    char unknown5690[0x18];
    VISoundDevice sound;        // 0x056A8
    VIScene scene;              // 0x06830
    VIFader fader;              // 0x0B448
    int running;                // 0x0B468
    int unknownB46C;
    VIPad pad;                  // 0x0B470
    char unknownB4D0[0xB6E8 - 0xB4D0];
    VIConsolePad buttons;       // 0x0B6E8
    VIConsolePad lastButtons;   // 0x0B73C
    char unknownB790[8];
    VIWindowManager windows;    // 0x0B798
    VIWndGenericRenderer renderer;  // 0x0B820
    VIWnd eula;                 // 0x15408
    char unknown1542C[0x17A30 - 0x1542C];
    int eulaDone;               // 0x17A30
};

int VIStation::Process()
{
    static int mActiveTries;
    int goOn = 1;
    int result = 0;
    if (eulaDone && eula.IsVisible()) {
        eula.Hide();
        windows.root = &renderer;
        windows.SetFocus(&renderer, true);
        renderer.RemoveChild(&eula);
    }
    eulaDone = 0;
    sound.Process();
    VIVect3 direction(0.0f, 0.0f, 10.0f);
    VIVect3 place(0.0f, 0.0f, 0.0f);
    direction = place;
    direction *= -1.0f;
    camera.Init(raster, place, direction, 55.0f, 640.0f / 448.0f, 0.1f, 1000.0f);
    raster.BeginScene();
    scene.SetTime(VITimer::GetTime());
    direction = VIVect3(0.0f, 0.0f, 1.0f);
    place = VIVect3(0.0f, 0.0f, -1.0f);
    camera(direction, place);
    lastButtons = buttons;
    pad.Read(buttons);
    scene.Render(camera);
    windows.Update();
    fader.Update();
    raster.EndScene();
    if (!running && fader.Amount() == 1.0f) {
        windows.root = 0;
        windows.SetFocus(0, true);
        goOn = 0;
    }
    if (!running) {
        if (++mActiveTries >= 16) {
            windows.root = 0;
            windows.SetFocus(0, true);
            goOn = 0;
        }
    }
    if (!goOn) {
        strcpy(user, renderer.User());
        strcpy(password, renderer.Password());
        result = renderer.Result();
    }
    return result;
}
