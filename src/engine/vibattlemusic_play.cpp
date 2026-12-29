// VIBattleMusic: starting a piece, and making it louder and softer. The classes are partial.

extern "C" int sprintf(char *to, const char *format, ...);
extern "C" int rand(void);
int VIGetFeatureFlags();

enum VISOUNDCLASS { VISOUNDCLASS_EFFECT, VISOUNDCLASS_MUSIC };

class VISound {
public:
    int unknown0[3];
    virtual ~VISound();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int IsLoaded();
};

class VISoundDevice {
public:
    VISound &Sound(int index);
    int Play(int sound, int priority, VISOUNDCLASS kind);
    int PlayBgm(int kind, const char *name);
    int SetVolume(int handle, float volume);
};

class VIScene {
public:
    VISoundDevice *Sound() const { return sound; }

    int unknown0[4840];
    VISoundDevice *sound;       // 0x4BA0
};

class VIBattleMusic {
public:
    int Play(int number);
    int Process();
    void Stop(bool now);
    void StopNow();
    int Preload(int number);

    VIScene *scene;             // 0x00
    int piece;                  // 0x04: 0 for none
    int state;                  // 0x08: 1 getting louder, 2 getting softer, 3 playing
    float volume;               // 0x0C
    float step;                 // 0x10
    int quick;                  // 0x14
    int sound;                  // 0x18
    int handle;                 // 0x1C
};

// 9 is one of the eight at random, -1 the one that was last.
int VIBattleMusic::Play(int number)
{
    if (!scene)
        return 0;
    VISoundDevice *device = scene->Sound();
    if (!device)
        return 0;
    if (VIGetFeatureFlags() & 0x100) {
        if (number == 9) {
            if (state == 0) {
                state = 3;
                piece = rand() % 8 + 1;
            }
        } else if (number != -1) {
            piece = number;
        }
        if (!piece) {
            Stop(false);
            return 0;
        }
        char name[256];
        sprintf(name, "bgm\\battle%02d.bgm", piece);
        device->PlayBgm(0, name);
        return 0;
    }
    quick = 0;
    if (number == -1) {
        if (piece == -1)
            return -1;
        number = piece;
    }
    if (number != piece) {
        Preload(number);
        piece = number;
    }
    if (state == 0) {
        if (handle != -1)
            StopNow();
        volume = 0.0f;
    }
    if (state != 3)
        state = 1;
    return 0;
}

int VIBattleMusic::Process()
{
    if (VIGetFeatureFlags() & 0x100)
        return 0;
    if (!scene)
        return 0;
    VISoundDevice *device = scene->Sound();
    if (!device)
        return 0;
    if (!piece)
        return 0;
    switch (state) {
    case 0:
        break;
    case 1:
        if (handle == -1) {
            if (sound == -1)
                return -1;
            if (!device->Sound(sound).IsLoaded())
                return 0;
            handle = device->Play(sound, 0, VISOUNDCLASS_MUSIC);
            device->SetVolume(handle, volume);
        }
        volume += step;
        if (volume >= 1.0f) {
            volume = 1.0f;
            state = 3;
        }
        device->SetVolume(handle, volume);
        break;
    case 2: {
        float change = 0.1f * step;
        float last = volume;
        if (quick)
            change = last - change * 10.0f;
        else
            change = last - change;
        volume = change;
        if (volume <= 0.0f) {
            StopNow();
            state = 0;
        } else {
            device->SetVolume(handle, volume);
        }
        break;
    }
    }
    return 0;
}
