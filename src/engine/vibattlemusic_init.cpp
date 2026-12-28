// srs/VIBattleMusic: Init. The class is partial.

extern "C" int sprintf(char *text, const char *format, ...);
int VIGetFeatureFlags();

class VIDictionary;
class VIScene;

class VIXm {
public:
    int SetRepeat(int on);
};

class VIESFParse {
public:
    VIESFParse();
    ~VIESFParse();
    int ParseSound(const char *name, VIScene &scene);

    int unknown[266];
};

class VISoundDevice {
public:
    int Stop(int handle);
    int StopBgm(int channel);
    VIXm *Sound(int index);
    int ReleaseSound(int sound, VIDictionary &dictionary);
};

class VIScene {
public:
    char pad0[19352];
    VIDictionary *dictionary;   // 0x4B98
    int f4B9C;
    VISoundDevice *sound;       // 0x4BA0
};

class VIBattleMusic {
public:
    int Init(VIScene *newScene);
    void StopNow();
    int Preload(int number);
    void Unload();

    VIScene *scene;             // 0x00
    int f4;
    int playing;                // 0x08
    int fC;
    float step;                 // 0x10
    int f14;
    int sound;                  // 0x18
    int handle;                 // 0x1C
};

int VIBattleMusic::Init(VIScene *newScene)
{
    scene = newScene;
    playing = 0;
    fC = 0;
    sound = f4 = -1;
    handle = -1;
    step = 0.01f;
    return 0;
}

void VIBattleMusic::StopNow()
{
    if (!scene)
        return;
    VISoundDevice *sound = scene->sound;
    if (!sound)
        return;
    if (VIGetFeatureFlags() & 0x100) {
        sound->StopBgm(0);
    } else if (handle != -1) {
        sound->Stop(handle);
        handle = -1;
    }
    playing = 0;
}

int VIBattleMusic::Preload(int number)
{
    char name[256];
    if (VIGetFeatureFlags() & 0x100)
        return 0;
    if (!scene)
        return 0;
    VISoundDevice *device = scene->sound;
    if (!device)
        return 0;
    sprintf(name, "bgm\\battle%d.esf", number);
    Unload();
    if (number > 0) {
        VIESFParse parse;
        sound = parse.ParseSound(name, *scene);
        if (sound >= 0)
            device->Sound(sound)->SetRepeat(1);
    }
    f4 = number;
    return number ? (sound < 0 ? -1 : 0) : 0;
}

void VIBattleMusic::Unload()
{
    if (VIGetFeatureFlags() & 0x100)
        return;
    if (!scene)
        return;
    VISoundDevice *device = scene->sound;
    if (!device)
        return;
    if (VIGetFeatureFlags() & 0x100) {
        device->StopBgm(0);
    } else if (handle != -1) {
        device->Stop(handle);
        handle = -1;
    }
    playing = 0;
    if (sound >= 0) {
        device->ReleaseSound(sound, *scene->dictionary);
        sound = -1;
    }
    f4 = -1;
}
