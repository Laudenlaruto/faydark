// VIStation::Init: the objects of the online lobby set up one after the other. The classes are partial.

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

extern "C" {
int printf(const char *format, ...);
char *strcpy(char *to, const char *from);
void *memset(void *to, int value, unsigned int size);
int sceGsSyncV(int mode);
}

void VIDisplayLoadingScreen(bool next);

class VIDictionary {
public:
    int Init(int size);

    char unknown0[0x56A8 - 0x5690];
};

class VIRaster {
public:
    int Init(void *memory, int width, int height, int depth);
    void SetWireframe(int on);
    void SetClearColor(const VIColor32F &color);

    char unknown0[0x5270 - 0x610];
};

class VICollide {
public:
    int Init();

    char unknown0[0x5690 - 0x5270];
};

class VISoundDevice {
public:
    int Init();

    char unknown0[0x6830 - 0x56A8];
};

class VIScene {
public:
    int Init(long time, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    void SetTimeOfDay(float hour);

    char unknown0[0xB3F0 - 0x6830];
};

class VIUI {
public:
    int Init(VIRaster *raster, VISoundDevice *sound, VIDictionary *dictionary);

    char unknown0[0xB448 - 0xB3F0];
};

void VISetWindowUI(VIUI *ui);

class VIFader {
public:
    int Init(VIRaster *raster, VIDictionary *dictionary, float value);
    void Begin(float target, float time);

    char unknown0[0x20];
};

class VIPad {
public:
    int Init(int port, int slot);

    char unknown0[0x60];
};

class VIKeyboard {
public:
    int Init();

    char unknown0[0xB794 - 0xB4D0];
};

class VIWnd {
public:
    void SetAppPtr(void *app);
    void SetFocus(VIWnd *wnd, bool on);

    int unknown0[9];
};

class VIWindowManager : public VIWnd {
public:
    void Init(VIPad *pad, VIKeyboard *keyboard);
    void SetRoot(VIWnd *wnd);

    char unknown24[0xB81C - 0xB798 - 0x24];
};

class VIWndGenericRenderer : public VIWnd {
public:
    void SetStationName(const char *name);
    void SetPassword(const char *password);
    void Init();

    char unknown24[0x15408 - 0xB820 - 0x24];
};

class VIWndEula : public VIWnd {
public:
    void Init();
    void SetText(const unsigned short *text, int length);

    char unknown24[0x17A30 - 0x15408 - 0x24];
};

class VIESFParse {
public:
    VIESFParse();
    ~VIESFParse();

    int unknown0[267];
};

class VICSFFile {
public:
    VICSFFile();
    int Parse(const char *name, VIESFParse &parse, VIScene &scene);

    int unknown0[2];
};

class VIString {
public:
    static void snprintf16(unsigned short *to, int size, const char *format, ...);
    static int strlen16(const unsigned short *text);
};

class VITimer {
public:
    static long GetTime();
};

class VIStation {
public:
    int Init(int newMode, const char *newHost, char *newUser, char *newPassword, const char *a, const char *b, int c);

    int mode;                   // 0x00000
    char host[0x400];           // 0x00004
    char user[0x100];           // 0x00404
    char password[0x100];       // 0x00504
    int unknown604[3];
    VIRaster raster;            // 0x00610
    VICollide collide;          // 0x05270
    VIDictionary dictionary;    // 0x05690
    VISoundDevice sound;        // 0x056A8
    VIScene scene;              // 0x06830
    VIUI ui;                    // 0x0B3F0
    VIFader fader;              // 0x0B448
    int padReady;               // 0x0B468
    int unknownB46C;
    VIPad pad;                  // 0x0B470
    VIKeyboard keyboard;        // 0x0B4D0
    int fB794;
    VIWindowManager windows;    // 0x0B798
    int fB81C;
    VIWndGenericRenderer renderer; // 0x0B820
    VIWndEula eula;             // 0x15408
    int f17A30;
    char f17A34[0x40];
    char f17A74[0x40];
    int f17AB4;
};

int VIStation::Init(int newMode, const char *newHost, char *newUser, char *newPassword, const char *a, const char *b, int c)
{
    mode = newMode;
    f17A30 = 0;
    strcpy(host, newHost);
    fB81C = 0;
    printf("station::init()\n");
    sceGsSyncV(0);
    sceGsSyncV(0);
    strcpy(user, newUser);
    strcpy(password, newPassword);
    printf("%s, %s\n", user, password);
    sceGsSyncV(0);
    sceGsSyncV(0);
    memset(f17A34, 0, sizeof(f17A34));
    memset(f17A74, 0, sizeof(f17A74));
    if (a)
        strcpy(f17A34, a);
    if (b)
        strcpy(f17A74, b);
    f17AB4 = c;
    pad.Init(0, 0);
    keyboard.Init();
    padReady = 1;
    printf("Pad/Kb init\n");
    sceGsSyncV(0);
    sceGsSyncV(0);
    if (raster.Init(0, 640, 448, 0) < 0) {
        printf("raster init failed\n");
        return -1;
    }
    printf("Raster Init\n");
    sceGsSyncV(0);
    sceGsSyncV(0);
    VIDisplayLoadingScreen(false);
    printf("Loading Screen\n");
    sceGsSyncV(0);
    sceGsSyncV(0);
    if (collide.Init() < 0)
        return -1;
    if (dictionary.Init(0) < 0)
        return -1;
    if (sound.Init() < 0)
        return -1;
    if (scene.Init(VITimer::GetTime(), dictionary, &raster, &sound, collide) < 0)
        return -1;
    if (ui.Init(&raster, &sound, &dictionary) < 0)
        return -1;
    VISetWindowUI(&ui);
    printf("Here, ui = %i\n", &ui);
    VIESFParse parse;
    VICSFFile file;
    if (file.Parse("data2\\ArialUI.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\ui.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\statui.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\pregame.csf", parse, scene) < 0)
        return -1;
    if (file.Parse("data2\\conui.csf", parse, scene) < 0)
        return -1;
    scene.SetTimeOfDay(12.0f);
    raster.SetWireframe(0);
    raster.SetClearColor(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
    fB794 = 0;
    windows.Init(&pad, &keyboard);
    renderer.SetAppPtr(this);
    renderer.SetStationName(newUser);
    renderer.SetPassword(newPassword);
    renderer.Init();
    unsigned short text[1024];
    memset(text, 0, sizeof(text));
    VIString::snprintf16(text, sizeof(text), "Connecting to SOEGames.net...");
    eula.SetAppPtr(this);
    eula.Init();
    eula.SetText(text, VIString::strlen16(text));
    windows.SetRoot(&renderer);
    windows.SetFocus(&renderer, true);
    fader.Init(&raster, &dictionary, 1.0f);
    fader.Begin(0.0f, 0.5f);
    return 0;
}
