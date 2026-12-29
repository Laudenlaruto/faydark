// VISetup::Init: everything the setup needs, from the pad to the first window. The classes are partial.

extern "C" int printf(const char *format, ...);

class VIRaster;
class VIDictionary;
class VISoundDevice;
class VICollide;
class VIScene;
class VIPad;

class VIColor32F {
public:
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VITimer {
public:
    static long GetTime();
};

class VIGameOptions {
public:
    int Load();
};

VIGameOptions *VIGetGameOptions();
void VIDisplayLoadingScreen(bool now);
int VISplashFxInit(VIRaster *raster, VIDictionary *dictionary);
extern VIPad *sPad;

class VIRaster {
public:
    int Init(void *memory, int width, int height, int depth);
    void SetWireframe(int on);
    void SetClearColor(const VIColor32F &color);

    int unknown0[4888];
};

class VICollide {
public:
    int Init();

    int unknown0[264];
};

class VIDictionary {
public:
    int Init(int size);

    int unknown0[6];
};

class VISoundDevice {
public:
    int Init();
    void Flush();

    int unknown0[1122];
};

class VIScene {
public:
    int Init(long time, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    void SetTimeOfDay(float hour);

    int unknown0[4848];
};

class VIUI {
public:
    int Init(VIRaster *raster, VISoundDevice *sound, VIDictionary *dictionary);

    int unknown0[22];
};

void VISetWindowUI(VIUI *ui);

class VIFader {
public:
    int Init(VIRaster *raster, VIDictionary *dictionary, float value);
    void Begin(float target, float time);

    int unknown0[8];
};

class VIPad {
public:
    int Init(int port, int slot);

    int unknown0[66];
    int f108;                   // 0x108
};

class VIWnd {
public:
    void SetAppPtr(void *app);
    void SetFocus(VIWnd *wnd, bool focus);

    int unknown0;
};

class VIKeyboard;

class VIWindowManager : public VIWnd {
public:
    int Init(VIPad *pad, VIKeyboard *keyboard);
    void SetRoot(VIWnd *wnd);

    int unknown4[32];
};

class VIWndSplash : public VIWnd {
public:
    int Init(VIScene *scene);

    int unknown4[2417];
};

class VIWndPatcher : public VIWnd {
public:
    int Init();

    int unknown4[4779];
};

class VIWndDnas : public VIWnd {
public:
    int Init(VIScene *scene);

    int unknown4[833];
};

class VIWndEula : public VIWnd {
public:
    int Init();

    int unknown4[2441];
};

class VIWndLegal : public VIWnd {
public:
    int Init();

    int unknown4[11];
};

class VIESFParse {
public:
    VIESFParse();
    ~VIESFParse();

    int unknown0[268];
};

class VICSFFile {
public:
    VICSFFile();
    int Parse(const char *name, VIESFParse &parse, VIScene &scene);

    int unknown0[4];
};

class VISetup {
public:
    int Init(int first);

    VIRaster raster;            // 0x00000
    VICollide collide;          // 0x04C60
    VIDictionary dictionary;    // 0x05080
    VISoundDevice sound;        // 0x05098
    VIScene scene;              // 0x06220
    VIUI ui;                    // 0x0ADE0
    VIFader fader;              // 0x0AE38
    VIPad pad;                  // 0x0AE58
    VIWindowManager windows;    // 0x0AF64
    VIWndSplash splash;         // 0x0AFE8
    VIWndPatcher patcher;       // 0x0D5B0
    VIWndDnas dnas;             // 0x12060
    VIWndEula eula;             // 0x12D68
    VIWndLegal legal;           // 0x15390
    int connected;              // 0x153C0
    int f153C4;                 // 0x153C4
    int f153C8;                 // 0x153C8
    int f153CC;                 // 0x153CC
    int unknown153D0[3];
    int f153DC;                 // 0x153DC
    int f153E0;                 // 0x153E0
};

int VISetup::Init(int first)
{
    f153C4 = -1;
    f153DC = 0;
    printf("INIT\n");
    pad.Init(0, 0);
    if (raster.Init(0, 640, 448, 1) < 0)
        return -1;
    if (collide.Init() < 0)
        return -1;
    if (dictionary.Init(0) < 0)
        return -1;
    if (sound.Init() < 0)
        return -1;
    if (scene.Init(VITimer::GetTime(), dictionary, &raster, &sound, collide) < 0)
        return -1;
    if (first)
        VIGetGameOptions()->Load();
    if (ui.Init(&raster, &sound, &dictionary) < 0)
        return -1;
    VISetWindowUI(&ui);
    VIESFParse parse;
    VICSFFile file;
    if (file.Parse("data2\\ArialUI.csf", parse, scene) < 0)
        return -1;
    VIDisplayLoadingScreen(true);
    if (file.Parse("data2\\ui.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\conui.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\statui.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\setup.csf", parse, scene) < 0)
        return -1;
    sound.Flush();
    scene.SetTimeOfDay(12.0f);
    raster.SetWireframe(0);
    raster.SetClearColor(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
    VISplashFxInit(&raster, &dictionary);
    pad.f108 = 0;
    windows.Init(&pad, 0);
    splash.Init(&scene);
    splash.SetAppPtr(this);
    patcher.Init();
    dnas.Init(&scene);
    legal.Init();
    eula.Init();
    f153CC = 0;
    windows.SetRoot(&legal);
    windows.SetFocus(&legal, true);
    fader.Init(&raster, &dictionary, 1.0f);
    fader.Begin(0.0f, 0.5f);
    f153C8 = 1;
    f153E0 = -1;
    connected = 0;
    sPad = &pad;
    return 0;
}
